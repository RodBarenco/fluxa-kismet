#!/usr/bin/env python3
"""Approximate checkpoint projection for offline FK calibration.

This tool is deliberately separate from the exact forecast ABI.  It learns a
state-to-state macro map from exact seeded OBS trajectories and always labels
its products as approximate.  Version 1 is state-only and therefore valid only
inside the scenario/parameter domain represented by its training table.
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import json
import math
from collections import defaultdict
from pathlib import Path

import numpy as np


MODEL_KIND = "fk-checkpoint-surrogate"
MODEL_VERSION = 1
SIGNED_FIELDS = {"climate_anomaly_ppm"}


def parse_positive_int(text: str) -> int:
    value = int(text)
    if value <= 0:
        raise argparse.ArgumentTypeError("expected a positive integer")
    return value


def parse_nonnegative_float(text: str) -> float:
    value = float(text)
    if not math.isfinite(value) or value < 0.0:
        raise argparse.ArgumentTypeError("expected a finite non-negative number")
    return value


def load_observations(path: Path):
    header = None
    trajectories = defaultdict(dict)
    digest = hashlib.sha256(path.read_bytes()).hexdigest()
    with path.open(newline="", encoding="utf-8") as handle:
        for row in csv.reader(handle):
            if not row:
                continue
            if row[0] == "OBS_HEADER":
                header = row[1:]
                continue
            if row[0] != "OBS":
                continue
            if header is None:
                raise ValueError("OBS_HEADER must precede OBS rows")
            if len(row) - 1 != len(header):
                raise ValueError("OBS row width does not match OBS_HEADER")
            values = {name: int(value) for name, value in zip(header, row[1:])}
            if "seed" not in values or "tick" not in values:
                raise ValueError("OBS_HEADER must contain seed and tick")
            seed = values.pop("seed")
            tick = values.pop("tick")
            if tick in trajectories[seed]:
                raise ValueError(f"duplicate seed/tick row: {seed}/{tick}")
            trajectories[seed][tick] = values
    if header is None or not trajectories:
        raise ValueError("no seeded OBS trajectory found")
    fields = [name for name in header if name not in ("seed", "tick")]
    for seed, rows in trajectories.items():
        if len(rows) < 2:
            raise ValueError(f"seed {seed} has fewer than two checkpoints")
    return fields, dict(trajectories), digest


def pairs_for(trajectories, fields, stride, allowed_seeds=None):
    features = []
    deltas = []
    metadata = []
    seeds = sorted(trajectories) if allowed_seeds is None else sorted(allowed_seeds)
    for seed in seeds:
        rows = trajectories[seed]
        for tick in sorted(rows):
            target = tick + stride
            if target not in rows:
                continue
            current = np.array([rows[tick][field] for field in fields], dtype=float)
            future = np.array([rows[target][field] for field in fields], dtype=float)
            features.append(np.concatenate((current, [float(tick)])))
            deltas.append(future - current)
            metadata.append((seed, tick, target))
    if not features:
        return np.empty((0, len(fields) + 1)), np.empty((0, len(fields))), []
    return np.vstack(features), np.vstack(deltas), metadata


def fit_model(trajectories, fields, stride, ridge, allowed_seeds=None):
    x, delta, metadata = pairs_for(
        trajectories, fields, stride, allowed_seeds=allowed_seeds)
    minimum = 4
    if len(x) < minimum:
        raise ValueError(
            f"stride {stride} has {len(x)} training pairs; need at least {minimum}")
    if ridge == 0.0 and len(x) < len(fields) + 2:
        raise ValueError("underdetermined fit requires positive ridge regularization")
    x_mean = x.mean(axis=0)
    x_scale = x.std(axis=0)
    x_scale[x_scale < 1.0] = 1.0
    delta_scale = delta.std(axis=0)
    state_scale = x[:, :-1].std(axis=0)
    delta_scale = np.maximum(delta_scale, np.maximum(state_scale * 0.01, 1.0))
    design = np.column_stack(((x - x_mean) / x_scale, np.ones(len(x))))
    target = delta / delta_scale
    penalty = np.eye(design.shape[1]) * ridge
    penalty[-1, -1] = 0.0
    coefficients = np.linalg.solve(
        design.T @ design + penalty, design.T @ target)
    return {
        "stride": stride,
        "ridge": ridge,
        "fields": fields,
        "x_mean": x_mean,
        "x_scale": x_scale,
        "delta_scale": delta_scale,
        "coefficients": coefficients,
        "training_pairs": len(metadata),
    }


def predict_array(model, tick, state):
    raw = np.concatenate((state, [float(tick)]))
    normalized = (raw - model["x_mean"]) / model["x_scale"]
    design = np.concatenate((normalized, [1.0]))
    predicted = state + (design @ model["coefficients"]) * model["delta_scale"]
    for index, field in enumerate(model["fields"]):
        if field not in SIGNED_FIELDS and predicted[index] < 0.0:
            predicted[index] = 0.0
    return predicted


def metric_scales(trajectories, fields):
    values = np.array([
        [row[field] for field in fields]
        for rows in trajectories.values() for row in rows.values()
    ], dtype=float)
    q25 = np.quantile(values, 0.25, axis=0)
    q75 = np.quantile(values, 0.75, axis=0)
    return np.maximum(q75 - q25, np.maximum(values.std(axis=0), 1.0))


def normalized_rmse(predicted, reference, scales):
    error = (np.asarray(predicted) - np.asarray(reference)) / scales
    return float(math.sqrt(np.mean(error * error)))


def smape(predicted, reference):
    predicted = np.asarray(predicted)
    reference = np.asarray(reference)
    denominator = np.abs(predicted) + np.abs(reference) + 1.0
    return float(np.mean(2.0 * np.abs(predicted - reference) / denominator))


def distribution_w1(predictions, references, scales):
    by_tick_pred = defaultdict(list)
    by_tick_ref = defaultdict(list)
    for key, value in predictions.items():
        by_tick_pred[key[1]].append(value)
    for key, value in references.items():
        by_tick_ref[key[1]].append(value)
    distances = []
    for tick in sorted(set(by_tick_pred) & set(by_tick_ref)):
        pred = np.sort(np.vstack(by_tick_pred[tick]), axis=0)
        ref = np.sort(np.vstack(by_tick_ref[tick]), axis=0)
        count = min(len(pred), len(ref))
        if count:
            distances.append(np.mean(np.abs(pred[:count] - ref[:count]) / scales))
    return float(np.mean(distances)) if distances else float("nan")


def evaluate_stride(trajectories, fields, stride, ridge,
                    rollout_start=None, rollout_end=None):
    if len(trajectories) < 3:
        raise ValueError("evaluation requires at least three seeds")
    scales = metric_scales(trajectories, fields)
    one_pred = []
    one_ref = []
    rollout_pred = {}
    rollout_ref = {}
    population_index = fields.index("population") if "population" in fields else None
    settlement_index = fields.index("settlements") if "settlements" in fields else None

    for holdout in sorted(trajectories):
        training = set(trajectories) - {holdout}
        model = fit_model(trajectories, fields, stride, ridge, training)
        rows = trajectories[holdout]
        for tick in sorted(rows):
            target = tick + stride
            if target not in rows:
                continue
            current = np.array([rows[tick][field] for field in fields], dtype=float)
            reference = np.array([rows[target][field] for field in fields], dtype=float)
            one_pred.append(predict_array(model, tick, current))
            one_ref.append(reference)

        tick = min(rows) if rollout_start is None else rollout_start
        if rollout_end is None:
            end_tick = tick + ((max(rows) - tick) // stride) * stride
        else:
            end_tick = rollout_end
        if tick not in rows or end_tick not in rows:
            raise ValueError(
                f"rollout window {tick}..{end_tick} absent for seed {holdout}")
        if end_tick <= tick or (end_tick - tick) % stride != 0:
            raise ValueError(
                f"rollout window {tick}..{end_tick} is not divisible by stride {stride}")
        state = np.array([rows[tick][field] for field in fields], dtype=float)
        while tick < end_tick:
            target = tick + stride
            if target not in rows:
                raise ValueError(
                    f"missing exact checkpoint {target} for seed {holdout}")
            state = predict_array(model, tick, state)
            reference = np.array([rows[target][field] for field in fields], dtype=float)
            rollout_pred[(holdout, target)] = state.copy()
            rollout_ref[(holdout, target)] = reference
            tick = target

    one_pred_array = np.vstack(one_pred)
    one_ref_array = np.vstack(one_ref)
    roll_pred_array = np.vstack(list(rollout_pred.values()))
    roll_ref_array = np.vstack(list(rollout_ref.values()))
    result = {
        "stride": stride,
        "rollout_start": min(trajectories[next(iter(trajectories))])
            if rollout_start is None else rollout_start,
        "rollout_end": (
            (min(trajectories[next(iter(trajectories))])
             if rollout_start is None else rollout_start)
            + ((max(trajectories[next(iter(trajectories))])
                - (min(trajectories[next(iter(trajectories))])
                   if rollout_start is None else rollout_start)) // stride) * stride
        ) if rollout_end is None else rollout_end,
        "macro_steps": (len(rollout_pred) // len(trajectories)),
        "seeds": len(trajectories),
        "one_step_samples": len(one_pred),
        "rollout_samples": len(rollout_pred),
        "one_step_nrmse": normalized_rmse(one_pred_array, one_ref_array, scales),
        "rollout_nrmse": normalized_rmse(roll_pred_array, roll_ref_array, scales),
        "rollout_smape": smape(roll_pred_array, roll_ref_array),
        "distribution_w1_normalized": distribution_w1(
            rollout_pred, rollout_ref, scales),
    }
    if population_index is not None:
        result["population_rollout_smape"] = smape(
            roll_pred_array[:, population_index], roll_ref_array[:, population_index])
    if settlement_index is not None:
        result["settlement_rollout_mae"] = float(np.mean(np.abs(
            roll_pred_array[:, settlement_index] - roll_ref_array[:, settlement_index])))
    return result


def serializable_model(model, source_hash):
    return {
        "kind": MODEL_KIND,
        "version": MODEL_VERSION,
        "approximate": True,
        "scope": "state-only; training scenario and parameter domain",
        "stride": model["stride"],
        "ridge": model["ridge"],
        "fields": model["fields"],
        "x_mean": model["x_mean"].tolist(),
        "x_scale": model["x_scale"].tolist(),
        "delta_scale": model["delta_scale"].tolist(),
        "coefficients": model["coefficients"].tolist(),
        "training_pairs": model["training_pairs"],
        "training_sha256": source_hash,
    }


def model_from_json(data):
    if data.get("kind") != MODEL_KIND or data.get("version") != MODEL_VERSION:
        raise ValueError("unsupported checkpoint surrogate model")
    if data.get("approximate") is not True:
        raise ValueError("model must be explicitly marked approximate")
    return {
        "stride": int(data["stride"]),
        "ridge": float(data["ridge"]),
        "fields": list(data["fields"]),
        "x_mean": np.asarray(data["x_mean"], dtype=float),
        "x_scale": np.asarray(data["x_scale"], dtype=float),
        "delta_scale": np.asarray(data["delta_scale"], dtype=float),
        "coefficients": np.asarray(data["coefficients"], dtype=float),
    }


def command_evaluate(args):
    fields, trajectories, source_hash = load_observations(args.csv)
    results = []
    for stride in args.strides:
        results.append(evaluate_stride(
            trajectories, fields, stride, args.ridge,
            args.rollout_start, args.rollout_end))
    print(json.dumps({
        "kind": "fk-checkpoint-surrogate-evaluation",
        "version": 1,
        "approximate": True,
        "training_sha256": source_hash,
        "fields": fields,
        "results": results,
    }, sort_keys=True, indent=2))


def command_fit(args):
    fields, trajectories, source_hash = load_observations(args.csv)
    model = fit_model(trajectories, fields, args.stride, args.ridge)
    args.output.write_text(
        json.dumps(serializable_model(model, source_hash), sort_keys=True, indent=2)
        + "\n", encoding="utf-8")


def command_select(args):
    fields, trajectories, source_hash = load_observations(args.csv)
    limits = {
        "rollout_nrmse": args.max_rollout_nrmse,
        "distribution_w1_normalized": args.max_distribution_w1,
        "population_rollout_smape": args.max_population_smape,
        "rollout_smape": args.max_all_fields_smape,
    }
    candidates = []
    for stride in args.strides:
        for ridge in args.ridges:
            metrics = evaluate_stride(
                trajectories, fields, stride, ridge,
                args.rollout_start, args.rollout_end)
            failures = [
                name for name, maximum in limits.items()
                if metrics[name] > maximum
            ]
            candidates.append({
                "stride": stride,
                "ridge": ridge,
                "accepted": not failures,
                "failed_limits": failures,
                "metrics": metrics,
            })
    accepted = [candidate for candidate in candidates if candidate["accepted"]]
    selected = None
    if accepted:
        selected = min(
            accepted,
            key=lambda candidate: (
                -candidate["stride"],
                candidate["metrics"]["rollout_nrmse"],
                candidate["ridge"],
            ))
    policy = {
        "kind": "fk-approximate-checkpoint-policy",
        "version": 1,
        "approximate": True,
        "causal_parameter": False,
        "selection_role": args.role,
        "status": "selected" if selected else "no_candidate_within_envelope",
        "training_sha256": source_hash,
        "fields": fields,
        "rollout_start": args.rollout_start,
        "rollout_end": args.rollout_end,
        "limits": limits,
        "candidate_count": len(candidates),
        "candidates": candidates,
        "selected_stride": selected["stride"] if selected else None,
        "selected_ridge": selected["ridge"] if selected else None,
        "selected_metrics": selected["metrics"] if selected else None,
    }
    canonical = json.dumps(policy, sort_keys=True, separators=(",", ":"))
    policy["policy_sha256"] = hashlib.sha256(canonical.encode("utf-8")).hexdigest()
    rendered = json.dumps(policy, sort_keys=True, indent=2) + "\n"
    if args.output:
        args.output.write_text(rendered, encoding="utf-8")
    else:
        print(rendered, end="")
    if selected and args.model_output:
        model = fit_model(
            trajectories, fields, selected["stride"], selected["ridge"])
        artifact = serializable_model(model, source_hash)
        artifact["selection_policy_sha256"] = policy["policy_sha256"]
        args.model_output.write_text(
            json.dumps(artifact, sort_keys=True, indent=2) + "\n",
            encoding="utf-8")
    if selected is None:
        raise SystemExit(3)


def command_predict(args):
    model = model_from_json(json.loads(args.model.read_text(encoding="utf-8")))
    source = json.loads(args.state.read_text(encoding="utf-8"))
    tick = int(source["tick"])
    state = np.array([float(source[field]) for field in model["fields"]])
    rows = []
    for _ in range(args.macro_steps):
        state = predict_array(model, tick, state)
        tick += model["stride"]
        row = {field: float(state[index]) for index, field in enumerate(model["fields"])}
        row["tick"] = tick
        rows.append(row)
    print(json.dumps({
        "kind": "fk-approximate-checkpoint-projection",
        "version": 1,
        "approximate": True,
        "stride": model["stride"],
        "checkpoints": rows,
    }, sort_keys=True, indent=2))


def build_parser():
    parser = argparse.ArgumentParser(description=__doc__)
    subparsers = parser.add_subparsers(dest="command", required=True)

    evaluate = subparsers.add_parser("evaluate", help="cross-validate temporal strides")
    evaluate.add_argument("csv", type=Path)
    evaluate.add_argument("--strides", type=lambda value: [
        parse_positive_int(item) for item in value.split(",")], required=True)
    evaluate.add_argument("--ridge", type=float, default=1.0)
    evaluate.add_argument("--rollout-start", type=int)
    evaluate.add_argument("--rollout-end", type=int)
    evaluate.set_defaults(handler=command_evaluate)

    fit = subparsers.add_parser("fit", help="fit one approximate macro-step model")
    fit.add_argument("csv", type=Path)
    fit.add_argument("--stride", type=parse_positive_int, required=True)
    fit.add_argument("--ridge", type=float, default=1.0)
    fit.add_argument("--output", type=Path, required=True)
    fit.set_defaults(handler=command_fit)

    select = subparsers.add_parser(
        "select", help="select the largest stride inside explicit error envelopes")
    select.add_argument("csv", type=Path)
    select.add_argument("--strides", type=lambda value: [
        parse_positive_int(item) for item in value.split(",")], required=True)
    select.add_argument("--ridges", type=lambda value: [
        parse_nonnegative_float(item) for item in value.split(",")], default=[1.0])
    select.add_argument("--rollout-start", type=int, required=True)
    select.add_argument("--rollout-end", type=int, required=True)
    select.add_argument("--max-rollout-nrmse", type=parse_nonnegative_float, required=True)
    select.add_argument("--max-distribution-w1", type=parse_nonnegative_float, required=True)
    select.add_argument("--max-population-smape", type=parse_nonnegative_float, required=True)
    select.add_argument("--max-all-fields-smape", type=parse_nonnegative_float, required=True)
    select.add_argument(
        "--role", choices=("exploratory", "calibration-selection"),
        default="exploratory")
    select.add_argument("--output", type=Path)
    select.add_argument("--model-output", type=Path)
    select.set_defaults(handler=command_select)

    predict = subparsers.add_parser("predict", help="roll out a fitted approximate model")
    predict.add_argument("--model", type=Path, required=True)
    predict.add_argument("--state", type=Path, required=True)
    predict.add_argument("--macro-steps", type=parse_positive_int, required=True)
    predict.set_defaults(handler=command_predict)
    return parser


def main():
    args = build_parser().parse_args()
    if hasattr(args, "ridge") and args.ridge < 0.0:
        raise SystemExit("--ridge must be non-negative")
    try:
        args.handler(args)
    except (ValueError, KeyError, np.linalg.LinAlgError) as error:
        raise SystemExit(f"checkpoint surrogate error: {error}") from error


if __name__ == "__main__":
    main()
