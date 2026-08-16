#!/usr/bin/env python3
"""Plot stride/error curves emitted by checkpoint_surrogate.py evaluate."""

import argparse
import json
from pathlib import Path

import matplotlib.pyplot as plt


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("evaluation", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--title", default="FK approximate checkpoint distance")
    args = parser.parse_args()

    document = json.loads(args.evaluation.read_text(encoding="utf-8"))
    if document.get("kind") != "fk-checkpoint-surrogate-evaluation":
        raise SystemExit("not a checkpoint surrogate evaluation")
    results = sorted(document["results"], key=lambda row: row["stride"])
    strides = [row["stride"] for row in results]
    labels = [f"{row['stride']} y\n{row['macro_steps']} macro-steps" for row in results]

    figure, axes = plt.subplots(1, 2, figsize=(13.5, 5.8))
    figure.suptitle(args.title, fontsize=14)

    left = axes[0]
    left.plot(strides, [row["one_step_nrmse"] for row in results],
              marker="o", linewidth=2, label="one-step NRMSE")
    left.plot(strides, [row["rollout_nrmse"] for row in results],
              marker="o", linewidth=2, label="recursive rollout NRMSE")
    left.plot(strides, [row["distribution_w1_normalized"] for row in results],
              marker="o", linewidth=2, label="distribution W1 (normalized)")
    left.set_title("Multivariate statistical distance")
    left.set_xlabel("Temporal stride and steps over common window")
    left.set_ylabel("Normalized distance (lower is better)")
    left.set_xticks(strides, labels)
    left.grid(alpha=0.25)
    left.legend()

    right = axes[1]
    right.plot(strides, [100.0 * row["population_rollout_smape"] for row in results],
               marker="o", linewidth=2, label="population rollout sMAPE")
    right.plot(strides, [100.0 * row["rollout_smape"] for row in results],
               marker="o", linewidth=2, label="all-fields rollout sMAPE")
    right.set_title("Relative recursive error")
    right.set_xlabel("Temporal stride and steps over common window")
    right.set_ylabel("sMAPE (%)")
    right.set_xticks(strides, labels)
    right.grid(alpha=0.25)
    right.legend()

    start = results[0]["rollout_start"]
    end = results[0]["rollout_end"]
    figure.text(
        0.5, 0.01,
        f"Common rollout window: {start}–{end}; leave-one-seed-out; "
        f"N={results[0]['seeds']} seeds. Approximate observer, not causal FK state.",
        ha="center", fontsize=9)
    figure.tight_layout(rect=(0, 0.05, 1, 0.94))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    figure.savefig(args.output, dpi=180)


if __name__ == "__main__":
    main()
