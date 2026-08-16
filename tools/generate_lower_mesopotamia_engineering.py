#!/usr/bin/env python3
"""Generate the 10-arc-minute M12 engineering-scale regional fixture.

This is deliberately not a historical geography dataset. It exercises the
regional storage, sparse population-placement, mobility, and replay paths while
the sourced GIS preparation pipeline is still pending.
"""

from __future__ import annotations

import hashlib
import json
import math
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "packs" / "synthetic-minimal" / "world.json"
TARGET = ROOT / "packs" / "lower-mesopotamia-engineering"
WIDTH = 36
HEIGHT = 30


def cell_id(x: int, y: int) -> int:
    return 100001 + y * WIDTH + x


def corridors(y: int) -> tuple[int, int]:
    # Two synthetic north-south river corridors that converge toward the south.
    euphrates = 14 - y // 10
    tigris = 20 + y // 12
    return euphrates, tigris


def cell_area_hectares(y: int) -> int:
    latitude = 29.0 + (y + 0.5) / 6.0
    radius_km = 6371.0088
    delta = math.pi / 1080.0
    phi = math.radians(latitude)
    area_km2 = radius_km * radius_km * delta * (
        math.sin(phi + delta / 2.0) - math.sin(phi - delta / 2.0)
    )
    return round(area_km2 * 100.0)


def make_cells() -> list[dict[str, int]]:
    cells: list[dict[str, int]] = []
    for y in range(HEIGHT):
        river_a, river_b = corridors(y)
        for x in range(WIDTH):
            distance = min(abs(x - river_a), abs(x - river_b))
            river_class = 2 if distance == 0 else 0
            soil = 850 if distance == 0 else 700 if distance == 1 else 350
            cultivable = 700_000 if distance == 0 else 500_000 if distance == 1 else 100_000
            potential = 2_000_000_000 if distance == 0 else 1_500_000_000 if distance == 1 else 180_000_000
            coast = 1 if y < 2 and x > 29 else 0
            land = 650_000 if coast == 1 else 1_000_000
            if cultivable > land:
                cultivable = land
            cells.append(
                {
                    "cell_id": cell_id(x, y),
                    "grid_x": x,
                    "grid_y": y,
                    "area_hectares": cell_area_hectares(y),
                    "land_fraction_ppm": land,
                    "mean_elevation_m": 8 + y * 3 + abs(x - 18),
                    "slope_permille": 3 + distance * 2,
                    "coast_flag": coast,
                    "river_class": river_class,
                    "annual_precip_mm": 110 + y * 5,
                    "mean_temp_millic": 27000 - y * 120,
                    "temp_seasonality_millic": 8500 + y * 40,
                    "soil_fertility_milli": soil,
                    "cultivable_fraction_ppm": cultivable,
                    "pasture_fraction_ppm": min(land - cultivable, 180_000),
                    "bioproductive_kcal_year": potential,
                }
            )
    return cells


def inhabited_coordinates() -> list[tuple[int, int]]:
    result: list[tuple[int, int]] = []
    for y in range(HEIGHT):
        river_a, river_b = corridors(y)
        for x in range(WIDTH):
            if min(abs(x - river_a), abs(x - river_b)) <= 1:
                result.append((x, y))
    return result


def center_coordinates() -> set[tuple[int, int]]:
    result: set[tuple[int, int]] = set()
    for y in (2, 7, 12, 17, 22, 27):
        river_a, river_b = corridors(y)
        result.add((river_a, y))
        result.add((river_b, y))
    return result


def allocate(total: int, coordinates: list[tuple[int, int]], centers: set[tuple[int, int]]) -> list[int]:
    weights = [8 if coordinate in centers else 1 for coordinate in coordinates]
    weight_total = sum(weights)
    values = [total * weight // weight_total for weight in weights]
    remainder = total - sum(values)
    for i in range(remainder):
        values[i % len(values)] += 1
    return values


def make_population() -> tuple[list[dict[str, int]], list[dict[str, int]]]:
    coordinates = inhabited_coordinates()
    centers = center_coordinates()
    group_totals = ((301, 60_000, 1), (302, 40_000, 2))
    populations = []
    placements = []
    first_center = sorted(centers, key=lambda item: (item[1], item[0]))[0]
    for population_id, total, profile in group_totals:
        populations.append(
            {
                "population_id": population_id,
                "cell_id": cell_id(*first_center),
                "people": total,
                "labor_profile_id": profile,
            }
        )
        values = allocate(total, coordinates, centers)
        for coordinate, people in zip(coordinates, values):
            placements.append(
                {
                    "population_id": population_id,
                    "cell_id": cell_id(*coordinate),
                    "people": people,
                }
            )
    return populations, placements


def make_edges() -> list[dict[str, int]]:
    inhabited = set(inhabited_coordinates())
    directed: set[tuple[tuple[int, int], tuple[int, int]]] = set()
    for x, y in inhabited:
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            neighbor = (x + dx, y + dy)
            if neighbor in inhabited:
                directed.add(((x, y), neighbor))
    for y in range(2, HEIGHT, 5):
        river_a, river_b = corridors(y)
        directed.add(((river_a, y), (river_b, y)))
        directed.add(((river_b, y), (river_a, y)))
    edges = []
    for origin, destination in sorted(directed):
        dx = destination[0] - origin[0]
        dy = destination[1] - origin[1]
        distance = round(math.sqrt((dx * 15_800) ** 2 + (dy * 18_530) ** 2))
        edges.append(
            {
                "from_cell_id": cell_id(*origin),
                "to_cell_id": cell_id(*destination),
                "distance_m": max(distance, 1),
                "travel_time_minutes": max(round(distance / 80.0), 1),
                "generalized_cost_milli": max(round(distance / 20.0), 1),
                "flags": 1,
            }
        )
    return edges


def main() -> None:
    source = json.loads(SOURCE.read_text(encoding="utf-8"))
    populations, placements = make_population()
    world = {
        "cells": make_cells(),
        "mobility_edges": make_edges(),
        "resources": source["resources"],
        "resource_occurrences": [],
        "initial_commodity_stocks": [
            {
                "cell_id": populations[0]["cell_id"],
                "resource_id": source["resources"][0]["resource_id"],
                "amount_units": 10000,
            },
            {
                "cell_id": populations[0]["cell_id"],
                "resource_id": source["resources"][1]["resource_id"],
                "amount_units": 100,
            },
        ],
        "production_recipes": [
            {
                "recipe_id": 601,
                "output_resource_id": source["resources"][1]["resource_id"],
                "output_units": 2,
                "labor_task_code": 5,
                "labor_units": 1,
                "capability_mechanism_code": 0,
                "maximum_batches_per_cell": 50,
            }
        ],
        "production_recipe_inputs": [
            {
                "recipe_id": 601,
                "input_resource_id": source["resources"][0]["resource_id"],
                "input_units": 3,
            }
        ],
        "commodity_interests": [
            {
                "cell_id": populations[0]["cell_id"],
                "resource_id": source["resources"][0]["resource_id"],
                "population_id": populations[0]["population_id"],
                "ownership_share_ppm": 600000,
                "control_share_ppm": 700000,
            },
            {
                "cell_id": populations[0]["cell_id"],
                "resource_id": source["resources"][0]["resource_id"],
                "population_id": populations[1]["population_id"],
                "ownership_share_ppm": 250000,
                "control_share_ppm": 100000,
            },
            {
                "cell_id": populations[0]["cell_id"],
                "resource_id": source["resources"][1]["resource_id"],
                "population_id": populations[0]["population_id"],
                "ownership_share_ppm": 500000,
                "control_share_ppm": 400000,
            },
            {
                "cell_id": populations[0]["cell_id"],
                "resource_id": source["resources"][1]["resource_id"],
                "population_id": populations[1]["population_id"],
                "ownership_share_ppm": 300000,
                "control_share_ppm": 300000,
            },
        ],
        "production_operators": [
            {
                "cell_id": populations[0]["cell_id"],
                "recipe_id": 601,
                "population_id": populations[0]["population_id"],
                "capacity_share_ppm": 700000,
                "output_share_ppm": 700000,
            },
            {
                "cell_id": populations[0]["cell_id"],
                "recipe_id": 601,
                "population_id": populations[1]["population_id"],
                "capacity_share_ppm": 100000,
                "output_share_ppm": 100000,
            },
        ],
        "initial_transferable_claims": [
            {
                "holder_population_id": populations[1]["population_id"],
                "issuer_population_id": populations[0]["population_id"],
                "resource_id": source["resources"][0]["resource_id"],
                "amount_units": 25,
            }
        ],
        "populations": populations,
        "population_placements": placements,
        "labor_life_course": source["labor_life_course"],
        "knowledge_definitions": source["knowledge_definitions"],
        "institution_definitions": source["institution_definitions"],
        "capability_effects": source["capability_effects"],
        "capability_applications": source["capability_applications"],
        "relation_contexts": [],
        "initial_knowledge": [
            {
                "cell_id": populations[0]["cell_id"],
                "knowledge_id": 401,
                "adoption_ppm": 800000,
                "institutionalized_flag": 1,
            }
        ],
        "settlements": [],
        "polities": [],
    }
    raw = json.dumps(world, ensure_ascii=False, separators=(",", ":")) + "\n"
    digest = hashlib.blake2b(raw.encode("utf-8"), digest_size=32).hexdigest()
    manifest = {
        "world_pack_id": "fk.lower-mesopotamia.engineering",
        "world_pack_name": "FK Lower Mesopotamia Engineering Grid",
        "world_pack_version": "1.2.0",
        "schema_version": "11.0.0",
        "minimum_fk_engine_version": "0.39.0",
        "minimum_fk_protocol_version": "0.17.0",
        "formula_profile": "fk-formulas-m12-producer-allocation/1.0.0",
        "calendar_model": "fixed-step",
        "coordinate_model": "engineering-lower-mesopotamia-10arcmin",
        "grid_model_version": "canonical-10arcmin-engineering/0.1.0",
        "grid_width": WIDTH,
        "grid_height": HEIGHT,
        "units_profile": "fk-m7-social-fixed-point-si/1.0.0",
        "required_modules": [],
        "optional_modules": [],
        "data_file": "world.json",
        "data_hash_algorithm": "blake2b-256",
        "data_hash": digest,
        "license": "CC0-1.0",
        "attribution": "Fluxa Kismet project",
        "provenance": "Synthetic M10 engineering-scale grid; not historical GIS data",
        "simulation_parameters": {
            "settlement_minimum_population": 1000,
            "climate_variability_ppm": 120000,
            "climate_persistence_ppm": 700000,
            "climate_spatial_coherence_ppm": 850000,
            "climate_production_sensitivity_ppm": 600000,
            # Class-D engineering priors: they exercise the generic mechanism
            # and are not fitted frequencies for ancient Mesopotamia.
            "drought_hazard_ppm": 20000,
            "flood_hazard_ppm": 25000,
            "storm_hazard_ppm": 8000,
            "wildfire_hazard_ppm": 5000,
            "geological_hazard_ppm": 1000,
            "drought_radius_cells": 30,
            "flood_radius_cells": 12,
            "storm_radius_cells": 15,
            "wildfire_radius_cells": 6,
            "geological_radius_cells": 4,
            "drought_max_duration_years": 5,
            "flood_max_duration_years": 2,
            "storm_max_duration_years": 2,
            "wildfire_max_duration_years": 3,
            "geological_max_duration_years": 1,
            "extreme_minimum_intensity_ppm": 250000,
            "extreme_climate_coupling_ppm": 100000,
            "extreme_cascade_coupling_ppm": 200000,
            "extreme_damage_recovery_ppm": 250000,
            "extreme_max_production_damage_ppm": 600000,
            # Class-D water-balance priors. These establish causal dimensions
            # and conservation; they are not a historical calibration.
            "soil_water_capacity_mm": 300,
            "initial_soil_water_fraction_ppm": 500000,
            "infiltration_fraction_ppm": 500000,
            "surface_retention_fraction_ppm": 100000,
            "groundwater_recharge_fraction_ppm": 50000,
            "groundwater_baseflow_fraction_ppm": 20000,
            "reference_evapotranspiration_mm": 900,
            "river_renewal_mm_per_class": 600,
            "crop_water_response_ppm": 800000,
            "drought_precipitation_reduction_ppm": 800000,
            "flood_surface_water_mm": 300,
            "initial_water_control_condition_ppm": 80000,
            "water_control_max_diversion_ppm": 500000,
            "water_control_decay_ppm": 50000,
            "water_control_build_rate_ppm": 150000,
            "water_control_labor_half_saturation": 20,
            "water_control_max_slope_permille": 50,
            "water_control_conveyance_reach_cells": 2,
            "water_control_source_withdrawal_ppm": 250000,
            "water_control_conveyance_retention_ppm": 900000,
            "water_control_max_lift_m": 2,
            # Class-D salinity/drainage priors. Salt mass is conserved; these
            # response values are deliberately not a Mesopotamian calibration.
            "initial_soil_salinity_mg_l": 400,
            "irrigation_water_salinity_mg_l": 700,
            "baseline_leaching_fraction_ppm": 100000,
            "initial_drainage_condition_ppm": 40000,
            "drainage_max_leaching_fraction_ppm": 700000,
            "salinity_yield_half_saturation_mg_l": 1500,
            "salinity_max_yield_damage_ppm": 700000,
            "groundwater_storage_capacity_mm": 1200,
            "initial_groundwater_salinity_mg_l": 1000,
            "capillary_rise_max_fraction_ppm": 200000,
            "waterlogging_half_saturation_ppm": 350000,
            "waterlogging_max_yield_damage_ppm": 500000,
            "drainage_max_groundwater_discharge_ppm": 300000,
            # Class-D landscape priors. Depth is physical; condition recovery
            # cannot recreate exported topsoil.
            "initial_topsoil_depth_mm": 300,
            "soil_formation_microm_per_year": 2,
            "river_deposition_microm_per_class_year": 3,
            "erosion_max_microm_per_year": 250,
            "erosion_runoff_half_saturation": 100000,
            "erosion_slope_half_saturation_permille": 25,
            "erosion_max_functional_damage_ppm": 12000,
            "passive_recovery_rate_ppm": 30000,
            "recovery_pressure_half_saturation_people": 500,
            "active_recovery_rate_ppm": 80000,
            "active_recovery_labor_half_saturation": 20,
            "recovery_max_yield_damage_ppm": 600000,
        },
        "budget": {
            "cell_count": len(world["cells"]),
            "resource_definition_count": len(world["resources"]),
            "resource_occurrence_count": 0,
            "initial_population_group_count": len(populations),
            "initial_population_placement_count": len(placements),
            "mobility_edge_count": len(world["mobility_edges"]),
            "knowledge_definition_count": len(world["knowledge_definitions"]),
            "institution_definition_count": len(world["institution_definitions"]),
            "capability_effect_count": len(world["capability_effects"]),
            "capability_application_count": len(world["capability_applications"]),
            "relation_context_count": 0,
            "labor_life_course_row_count": len(world["labor_life_course"]),
            "initial_knowledge_state_count": 1,
            "initial_settlement_count": 0,
            "initial_polity_count": 0,
        },
    }
    TARGET.mkdir(parents=True, exist_ok=True)
    (TARGET / "world.json").write_text(raw, encoding="utf-8")
    (TARGET / "manifest.json").write_text(
        json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(
        f"generated cells={len(world['cells'])} edges={len(world['mobility_edges'])} "
        f"placements={len(placements)} hash={digest}"
    )


if __name__ == "__main__":
    main()
