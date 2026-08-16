#!/usr/bin/env python3
"""Compare checkpoint-surrogate error curves across World Packs."""

import argparse
import json
from pathlib import Path

import matplotlib.pyplot as plt


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--series", action="append", required=True,
                        help="LABEL=EVALUATION_JSON")
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()

    series = []
    for item in args.series:
        label, separator, path = item.partition("=")
        if not separator:
            raise SystemExit("--series must use LABEL=PATH")
        document = json.loads(Path(path).read_text(encoding="utf-8"))
        if document.get("kind") != "fk-checkpoint-surrogate-evaluation":
            raise SystemExit(f"invalid evaluation: {path}")
        series.append((label, sorted(document["results"], key=lambda row: row["stride"])))

    figure, axes = plt.subplots(1, 2, figsize=(14.5, 6.2))
    figure.suptitle("FK checkpoint surrogate — sensitivity to map and population", fontsize=14)
    for label, results in series:
        strides = [row["stride"] for row in results]
        axes[0].plot(strides, [row["rollout_nrmse"] for row in results],
                     marker="o", linewidth=2, label=label)
        axes[1].plot(strides, [100.0 * row["population_rollout_smape"] for row in results],
                     marker="o", linewidth=2, label=label)

    axes[0].set_title("Multivariate recursive distance")
    axes[0].set_ylabel("Rollout NRMSE (lower is better)")
    axes[1].set_title("Population recursive error")
    axes[1].set_ylabel("Population sMAPE (%)")
    for axis in axes:
        axis.set_xlabel("Temporal stride (years)")
        axis.set_xticks([10, 20, 40])
        axis.grid(alpha=0.25)
        axis.legend(fontsize=9)
    figure.text(
        0.5, 0.01,
        "Common window 20–100; four seeds; leave-one-seed-out; ridge=1.0. "
        "Approximate observations only.", ha="center", fontsize=9)
    figure.tight_layout(rect=(0, 0.05, 1, 0.94))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    figure.savefig(args.output, dpi=180)


if __name__ == "__main__":
    main()
