#!/usr/bin/env python3
"""Render read-only FK spatial checkpoints while a forecast branch advances."""

from __future__ import annotations

import argparse
import colorsys
import math
import os
from pathlib import Path
import signal
import subprocess
import sys

os.environ.setdefault("MPLCONFIGDIR", "/tmp/fk-matplotlib")
os.environ.setdefault("XDG_CACHE_HOME", "/tmp/fk-cache")
Path(os.environ["MPLCONFIGDIR"]).mkdir(parents=True, exist_ok=True)
Path(os.environ["XDG_CACHE_HOME"]).mkdir(parents=True, exist_ok=True)

import matplotlib.pyplot as plt
from matplotlib.lines import Line2D
from matplotlib.patches import Patch
import numpy as np


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_HORIZONS = "100,200,300,400,500,600,700,800,900,1000,1100,1200"
HISTORICAL_TICKS = np.array([0, 100, 200, 300, 400, 500, 600, 900, 1000, 1100, 1200])
HISTORICAL_POPULATION = np.array(
    [100000, 120000, 140000, 170000, 200000, 230000, 250000, 250000, 180000, 140000, 120000]
)


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Plot the synthetic Lower Mesopotamia FK trajectory from C ABI buffers."
    )
    parser.add_argument("--horizons", default=DEFAULT_HORIZONS)
    parser.add_argument("--save-dir", type=Path)
    parser.add_argument("--headless", action="store_true")
    parser.add_argument("--pause", type=float, default=0.15)
    return parser.parse_args()


def render_checkpoint(
    figure: plt.Figure,
    observation: dict[str, int],
    cells: list[dict[str, int]],
    terrain: dict[int, dict[str, int]],
    groups: list[dict[str, int]],
    trajectory: list[dict[str, int]],
    save_dir: Path | None,
    pause: float,
    headless: bool,
) -> None:
    figure.clear()
    map_axis, curve_axis = figure.subplots(1, 2)
    width = max(cell["x"] for cell in cells) + 1
    height = max(cell["y"] for cell in cells) + 1
    terrain_image = np.zeros((height, width, 3), dtype=np.float64)
    bioproductivity_values = [
        max(item["bioproductive_kcal_year"], 1) for item in terrain.values()
    ]
    precipitation_values = [item["annual_precip_mm"] for item in terrain.values()]
    minimum_log_bio = math.log1p(min(bioproductivity_values))
    maximum_log_bio = math.log1p(max(bioproductivity_values))
    minimum_precipitation = min(precipitation_values)
    maximum_precipitation = max(precipitation_values)
    desert = np.array([0.76, 0.64, 0.42])
    fertile = np.array([0.18, 0.62, 0.24])
    shallow_water = np.array([0.18, 0.48, 0.78])
    river_water = np.array([0.08, 0.32, 0.68])
    for item in terrain.values():
        productivity = (
            math.log1p(max(item["bioproductive_kcal_year"], 1)) - minimum_log_bio
        ) / max(maximum_log_bio - minimum_log_bio, 1e-12)
        rainfall = (item["annual_precip_mm"] - minimum_precipitation) / max(
            maximum_precipitation - minimum_precipitation, 1
        )
        fertility = min(max(item["soil_fertility_milli"] / 1000.0, 0.0), 1.0)
        cultivable = min(max(item["cultivable_fraction_ppm"] / 1_000_000.0, 0.0), 1.0)
        green_weight = min(
            max(0.4 * productivity + 0.25 * fertility + 0.2 * cultivable + 0.15 * rainfall, 0.0),
            1.0,
        )
        color = desert * (1.0 - green_weight) + fertile * green_weight
        water_fraction = 1.0 - min(max(item["land_fraction_ppm"] / 1_000_000.0, 0.0), 1.0)
        if water_fraction > 0:
            color = color * (1.0 - water_fraction) + shallow_water * water_fraction
        if item["river_class"] > 0:
            color = color * 0.45 + river_water * 0.55
        terrain_image[item["y"], item["x"]] = color

    group_rows_by_cell: dict[int, list[dict[str, int]]] = {}
    for group in groups:
        group_rows_by_cell.setdefault(group["current_cell_id"], []).append(group)
    population_x: list[int] = []
    population_y: list[int] = []
    population_sizes: list[float] = []
    population_colors: list[tuple[float, float, float]] = []
    settlement_x: list[int] = []
    settlement_y: list[int] = []
    settlement_sizes: list[float] = []
    for cell in cells:
        if cell["population"] > 0:
            population_x.append(cell["x"])
            population_y.append(cell["y"])
            population_sizes.append(max(6.0, math.sqrt(cell["population"]) * 0.9))
            mixed = np.zeros(3, dtype=np.float64)
            group_total = 0
            for group in group_rows_by_cell.get(cell["cell_id"], []):
                origin = terrain.get(group["origin_cell_id"])
                if origin is None:
                    hue = (group["group_id"] * 0.61803398875) % 1.0
                else:
                    hue = (
                        0.55 * origin["x"] / max(width - 1, 1)
                        + 0.25 * origin["y"] / max(height - 1, 1)
                    ) % 1.0
                color = np.array(colorsys.hsv_to_rgb(hue, 0.72, 0.95))
                mixed += color * group["people"]
                group_total += group["people"]
            if group_total > 0:
                mixed /= group_total
                population_colors.append(tuple(mixed))
            else:
                population_colors.append((0.95, 0.95, 0.95))
        if cell["settlement_population"] > 0:
            settlement_x.append(cell["x"])
            settlement_y.append(cell["y"])
            settlement_sizes.append(max(15.0, math.sqrt(cell["settlement_population"]) * 5.0))

    map_axis.imshow(terrain_image, origin="lower")
    if population_x:
        map_axis.scatter(
            population_x,
            population_y,
            s=population_sizes,
            c=population_colors,
            alpha=0.82,
            edgecolors="#202020",
            linewidths=0.25,
        )
    if settlement_x:
        map_axis.scatter(
            settlement_x,
            settlement_y,
            s=settlement_sizes,
            facecolors="none",
            edgecolors="#ff4d4d",
            linewidths=1.2,
        )
    tick = observation["tick"]
    year_bce = 4000 - tick
    map_axis.set_title(
        f"Lower Mesopotamia engineering grid — {year_bce} BCE\n"
        f"population {observation['population']:,}; urban {observation['urban_share_ppm']/10000:.1f}%"
    )
    map_axis.set_xlabel("grid x")
    map_axis.set_ylabel("grid y")
    map_axis.legend(
        handles=[
            Patch(facecolor=desert, label="lower productivity"),
            Patch(facecolor=fertile, label="higher productivity"),
            Patch(facecolor=river_water, label="river"),
            Line2D([0], [0], marker="o", color="none", markerfacecolor="#eeeeee",
                   markeredgecolor="#202020", label="population / provenance", markersize=7),
            Line2D([0], [0], marker="o", color="none", markerfacecolor="none",
                   markeredgecolor="#ff4d4d", label="settlement", markersize=9),
        ],
        loc="lower left",
        fontsize=8,
    )

    ticks = np.array([item["tick"] for item in trajectory])
    simulated = np.array([item["population"] for item in trajectory])
    curve_axis.plot(ticks, simulated, "o-", label="FK current")
    curve_axis.plot(
        HISTORICAL_TICKS,
        HISTORICAL_POPULATION,
        "s--",
        label="provisional historical envelope",
    )
    curve_axis.set_title(
        f"Century trajectory\n"
        f"largest {observation['largest']:,}; settlements {observation['settlements']}"
    )
    curve_axis.set_xlabel("years since 4000 BCE")
    curve_axis.set_ylabel("regional population")
    curve_axis.grid(alpha=0.25)
    curve_axis.legend()
    figure.tight_layout(rect=(0.0, 0.0, 1.0, 0.94))

    if save_dir is not None:
        save_dir.mkdir(parents=True, exist_ok=True)
        figure.savefig(save_dir / f"mesopotamia_tick_{tick:04d}.png", dpi=150)
    if not headless:
        figure.canvas.draw_idle()
        plt.pause(max(pause, 0.001))


def main() -> int:
    args = parse_args()
    command = [
        str(ROOT / "tools" / "run_forecast.sh"),
        "packs/lower-mesopotamia-engineering",
        "4000",
        args.horizons,
        "--spatial",
    ]
    environment = os.environ.copy()
    environment["FK_FORECAST_TIMEOUT_SECONDS"] = "900"
    process = subprocess.Popen(
        command,
        cwd=ROOT,
        env=environment,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        bufsize=1,
        start_new_session=True,
    )
    observation_header: list[str] = []
    cell_header: list[str] = []
    observations: dict[int, dict[str, int]] = {}
    cells: dict[int, list[dict[str, int]]] = {}
    terrain_header: list[str] = []
    group_header: list[str] = []
    terrain: dict[int, dict[str, int]] = {}
    groups: dict[int, list[dict[str, int]]] = {}
    trajectory: list[dict[str, int]] = []
    figure = plt.figure(figsize=(13, 5.8))
    if not args.headless:
        plt.ion()

    try:
        assert process.stdout is not None
        for raw_line in process.stdout:
            line = raw_line.strip()
            if line.startswith("OBS_HEADER,"):
                observation_header = line.split(",")[1:]
            elif line.startswith("CELL_HEADER,"):
                cell_header = line.split(",")[1:]
            elif line.startswith("TERRAIN_HEADER,"):
                terrain_header = line.split(",")[1:]
            elif line.startswith("GROUP_HEADER,"):
                group_header = line.split(",")[1:]
            elif line.startswith("OBS,"):
                values = [int(value) for value in line.split(",")[1:]]
                observation = dict(zip(observation_header, values, strict=True))
                observations[observation["tick"]] = observation
            elif line.startswith("CELL,"):
                values = [int(value) for value in line.split(",")[1:]]
                cell = dict(zip(cell_header, values, strict=True))
                cells.setdefault(cell["tick"], []).append(cell)
            elif line.startswith("TERRAIN,"):
                values = [int(value) for value in line.split(",")[1:]]
                item = dict(zip(terrain_header, values, strict=True))
                terrain[item["cell_id"]] = item
            elif line.startswith("GROUP,"):
                values = [int(value) for value in line.split(",")[1:]]
                group = dict(zip(group_header, values, strict=True))
                groups.setdefault(group["tick"], []).append(group)
            elif line.startswith("CHECKPOINT_END,"):
                tick = int(line.split(",", 1)[1])
                observation = observations[tick]
                trajectory.append(observation)
                render_checkpoint(
                    figure,
                    observation,
                    cells[tick],
                    terrain,
                    groups.get(tick, []),
                    trajectory,
                    args.save_dir,
                    args.pause,
                    args.headless,
                )
                print(
                    f"rendered tick={tick} year_bce={4000-tick} "
                    f"population={observation['population']} cells={len(cells[tick])}",
                    flush=True,
                )
            elif line:
                print(line, file=sys.stderr, flush=True)
        return_code = process.wait()
        if return_code != 0:
            print(f"forecast process exited with status {return_code}", file=sys.stderr)
            return return_code
    finally:
        if process.poll() is None:
            os.killpg(process.pid, signal.SIGTERM)
            try:
                process.wait(timeout=5)
            except subprocess.TimeoutExpired:
                os.killpg(process.pid, signal.SIGKILL)
                process.wait()
        if not args.headless:
            plt.ioff()

    if not args.headless:
        plt.show()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
