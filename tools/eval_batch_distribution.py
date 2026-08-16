#!/usr/bin/env python3
"""Evaluate checkpoint batches without feeding observers back into causality.

Input is the seeded OBS + ACTIVITY stream produced by tools/run_batch.sh.
The default classifier is an engineering example, not historical calibration.
"""

import argparse
import collections
import csv
import statistics
import sys


def classify(population, settlements, urban_share_ppm):
    if settlements >= 15 and population >= 100000 and urban_share_ppm >= 120000:
        return "STRONG"
    if settlements >= 10 and population >= 80000:
        return "PARTIAL"
    return "NO_MATCH"


def parse_args():
    parser = argparse.ArgumentParser()
    parser.add_argument("csv", help="seeded batch CSV from run_batch.sh")
    parser.add_argument("--sentinel", default="urban_formation_engineering")
    parser.add_argument(
        "--window", default="150,350",
        help="plausible observer window as start,end ticks")
    return parser.parse_args()


def percentile(values, fraction):
    ordered = sorted(values)
    if not ordered:
        return 0.0
    position = (len(ordered) - 1) * fraction
    lower = int(position)
    upper = min(lower + 1, len(ordered) - 1)
    weight = position - lower
    return ordered[lower] * (1.0 - weight) + ordered[upper] * weight


def load_rows(path):
    observations = collections.defaultdict(list)
    activities = collections.defaultdict(dict)
    with open(path, newline="", encoding="utf-8") as handle:
        for parts in csv.reader(handle):
            if not parts:
                continue
            try:
                if parts[0] == "OBS" and len(parts) >= 8:
                    seed = int(parts[1])
                    observations[seed].append({
                        "tick": int(parts[2]),
                        "population": int(parts[3]),
                        "settlements": int(parts[4]),
                        "urban_share_ppm": int(parts[7]),
                    })
                elif parts[0] == "ACTIVITY" and len(parts) == 11:
                    seed = int(parts[1])
                    tick = int(parts[2])
                    activities[seed][tick] = {
                        "total": int(parts[3]),
                        "simulation": int(parts[4]),
                        "active": int(parts[5]),
                        "frontier": int(parts[6]),
                        "dormant": int(parts[7]),
                        "active_edges": int(parts[8]),
                        "frontier_edges": int(parts[9]),
                        "group_execution": int(parts[10]),
                    }
            except ValueError:
                continue
    for trajectory in observations.values():
        trajectory.sort(key=lambda row: row["tick"])
    return observations, activities


def timing_interval(trajectory):
    previous_tick = 0
    for row in trajectory:
        if row["settlements"] >= 10:
            return previous_tick, row["tick"]
        previous_tick = row["tick"]
    return None


def print_activity_distribution(activities):
    by_tick = collections.defaultdict(list)
    for seed_rows in activities.values():
        for tick, row in seed_rows.items():
            by_tick[tick].append(row)
    if not by_tick:
        print("no ACTIVITY rows found")
        return
    print("# Activity by checkpoint (median [Q1,Q3])")
    for tick in sorted(by_tick):
        rows = by_tick[tick]
        active = [row["active"] for row in rows]
        frontier = [row["frontier"] for row in rows]
        dormant = [row["dormant"] for row in rows]
        simulation = [row["simulation"] for row in rows]
        group_execution = [row["group_execution"] for row in rows]
        live_share = [
            (row["active"] + row["frontier"]) / row["total"]
            if row["total"] else 0.0 for row in rows
        ]
        print(
            f"tick={tick} n={len(rows)} "
            f"active={statistics.median(active):g}"
            f"[{percentile(active, 0.25):g},{percentile(active, 0.75):g}] "
            f"frontier={statistics.median(frontier):g}"
            f"[{percentile(frontier, 0.25):g},{percentile(frontier, 0.75):g}] "
            f"dormant={statistics.median(dormant):g} "
            f"live_share={statistics.median(live_share):.1%} "
            f"simulation={statistics.median(simulation):g} "
            f"group_execution={statistics.median(group_execution):g}")


def main():
    args = parse_args()
    window = [int(value) for value in args.window.split(",")]
    if len(window) != 2 or window[0] > window[1]:
        print("invalid --window; expected start,end", file=sys.stderr)
        return 2
    observations, activities = load_rows(args.csv)
    if not observations:
        print("no seeded OBS rows found", file=sys.stderr)
        return 2

    result_counts = collections.Counter()
    timing_counts = collections.Counter()
    intervals = []
    for seed in sorted(observations):
        trajectory = observations[seed]
        final = trajectory[-1]
        result = classify(
            final["population"], final["settlements"],
            final["urban_share_ppm"])
        result_counts[result] += 1
        if result not in ("STRONG", "PARTIAL"):
            continue
        interval = timing_interval(trajectory)
        if interval is None:
            timing_counts["TOO_LATE"] += 1
            continue
        intervals.append(interval)
        lower, upper = interval
        if upper < window[0]:
            timing_counts["TOO_EARLY"] += 1
        elif lower > window[1]:
            timing_counts["TOO_LATE"] += 1
        else:
            timing_counts["PLAUSIBLE_OR_OVERLAPPING"] += 1

    count = len(observations)
    print(f"# Sentinel: {args.sentinel} N={count} window={window[0]}..{window[1]}")
    print("# Thresholds are engineering observer phi, not causal theta.")
    for result in ("STRONG", "PARTIAL", "NO_MATCH"):
        value = result_counts[result]
        print(f"{result}={value} ({value / count:.1%})")
    if intervals:
        widths = [upper - lower for lower, upper in intervals]
        print(
            "tau_settlements>=10 is interval-censored: "
            f"n={len(intervals)} median_width={statistics.median(widths):g} ticks")
        for result in ("PLAUSIBLE_OR_OVERLAPPING", "TOO_EARLY", "TOO_LATE"):
            value = timing_counts[result]
            print(f"timing {result}={value} ({value / len(intervals):.1%})")
    else:
        print("no interval-censored tau")
    print_activity_distribution(activities)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
