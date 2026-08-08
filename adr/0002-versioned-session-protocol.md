# ADR 0002: Versioned session protocol and state transfer

- Status: Accepted
- Date: 2026-08-08

## Context

A long-lived host needs to create and control simulations, submit commands,
consume events, inspect status, and synchronize state. These interactions must
remain predictable across process boundaries and future engine evolution.

## Decision

All host interaction goes through a versioned protocol facade. A session has an
explicit lifecycle and monotonically advancing tick and revision values.
Commands and events use ordered queues. State transfer supports full snapshots
and revision-based deltas, while each snapshot carries the relevant protocol,
engine, dataset, formula, profile, scenario, parameter, and Fluxa runtime
versions. JSON is retained only as a control and debugging representation.

## Consequences

- Hosts depend on a stable contract rather than internal Fluxa blocks.
- Snapshot metadata makes replay inputs and compatibility visible.
- Invalid lifecycle transitions and stale delta bases can be rejected cleanly.
- A production high-throughput data plane may replace JSON without changing the
  logical protocol.
