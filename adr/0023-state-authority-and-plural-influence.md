# ADR 0023: State authority and plural group influence

- Status: Accepted
- Date: 2026-08-09

## Context

If political complexity eventually produces a State-like structure, identifying
a ruling group or coalition must not erase the influence of everyone else.
Holding an office, controlling the agenda, being pivotal in a decision, and
successfully implementing a rule are different forms of power. Even highly
centralized rule depends on administrative agents, resources, local brokers,
compliance, and the capacity to reach society.

Dahl formalizes power as a relation rather than a substance possessed in the
abstract. Bachrach and Baratz add agenda control and nondecision to visible
decisions. Shapley and Shubik show that decision power need not be proportional
to nominal voting weight. Tsebelis shows how veto players constrain change.
Acemoglu and Robinson distinguish institutional/de-jure from resource-based
de-facto political power. Mann distinguishes decisions taken without routine
consultation from the infrastructural ability to implement them throughout
society. These mechanisms reject both total ruler control and automatic equal
influence.

## Decision

### 1. A State is not a 100% control flag

State-like recognition remains an emergent Sentinel interpretation over
persistent institutions, jurisdiction, administration, extraction, claims, and
enforcement. If authoritative state structures exist, the ruling group or
coalition receives asymmetric agenda and command capacity, not exclusive causal
ownership of the polity.

The engine must never assign `influence=1` to the ruler and zero to every other
group merely because a State exists. Complete control may only be approached as
an observed outcome of several bounded mechanisms and must remain contestable.

### 2. Authority is separated by domain and mechanism

For group or coalition `g` and political domain `d`, future state must keep at
least:

```text
J[g,d] = de-jure office and rule authority
F[g,d] = de-facto material and network influence
A[g,d] = agenda-setting capacity
V[g,d] = pivotal or veto capacity under the current decision rule
B[g,d] = administrative and implementation reach
L[g,d] = legitimacy and expected compliance
```

Military command, taxation, law, ritual authority, information, irrigation,
trade regulation, and local administration may have different distributions.
One group may dominate one domain while depending on another group in another.

### 3. Ruling status and influence distribution are distinct

The ruling coalition is identified by offices, recognized command links, and
the applicable decision rule. Influence remains a normalized distribution over
all relevant groups and organizations. The current entropy-based centralization
can describe concentration, but it does not identify legal authority or prove
that the largest source can implement a decision.

A future influence family may combine bounded evidence:

```text
raw_influence[g,d] = F(J, F, A, V, B, L,
                       population, production, knowledge,
                       organization, coercive capacity, networks)
influence[g,d] = raw_influence[g,d] / sum_h raw_influence[h,d]
```

This is a required structure, not a calibrated formula or permission to assign
arbitrary weights.

### 4. Decision and realized effect are separate events

The political pipeline must preserve:

```text
proposal -> agenda admission -> decision rule / veto
         -> authoritative command -> administrative transmission
         -> local compliance, negotiation, evasion, or resistance
         -> realized material effect
```

A ruler may issue a command that is diluted, delayed, redirected, locally
negotiated, or not executed. Non-ruling groups influence outcomes through
coalition support, pivotality, specialized knowledge, administration,
production and logistics, local legitimacy, collective action, exit, and
resistance. Agenda exclusion must also be observable because power can prevent
an issue from reaching a formal decision.

### 5. Complexity changes organization, not human causality

Increasing political complexity may add offices, layers, jurisdictions,
delegation, records, taxation, and enforcement. It does not switch the model
from distributed influence to omnipotent command. More infrastructure can
increase implementation reach while also introducing principal-agent problems,
local bargaining, information loss, and competing offices.

## Required validation before implementation

- Influence shares remain bounded, normalized, and observable by domain.
- Ruling status alone cannot force every outcome or erase other groups.
- A command with zero implementation reach has no direct material effect.
- De-jure and de-facto power can vary independently in tests.
- Explicit decision rules determine pivotal/veto power; nominal weights are not
  assumed to equal causal power.
- Same-seed ablations isolate agenda, decision, transmission, compliance, and
  resistance consumers.
- Sentinel receives both ordered policy and realized effect.

## Consequences

- “O grupo no poder manda” means privileged agenda, office, and command access.
- “Os outros influenciam” remains mechanically true even under high
  centralization.
- State capacity, authoritarian concentration, legitimacy, and actual policy
  execution remain distinct observables.
- This contract follows multigroup relations and coalitions and precedes fiscal,
  legal, coercive, and territorial State implementation.

## References

- Dahl, “The Concept of Power”: https://doi.org/10.1002/bs.3830020303
- Bachrach and Baratz, “Two Faces of Power”:
  https://doi.org/10.2307/1952796
- Shapley and Shubik, “A Method for Evaluating the Distribution of Power in a
  Committee System”: https://doi.org/10.2307/1951053
- Tsebelis, “Decision Making in Political Systems”:
  https://doi.org/10.1017/S0007123400007225
- Acemoglu and Robinson, “De Facto Political Power and Institutional
  Persistence”: https://doi.org/10.1257/000282806777212549
- Mann, “The Autonomous Power of the State”:
  https://doi.org/10.1017/S0003975600004239
- Besley and Persson, “The Origins of State Capacity”:
  https://doi.org/10.1257/aer.99.4.1218

