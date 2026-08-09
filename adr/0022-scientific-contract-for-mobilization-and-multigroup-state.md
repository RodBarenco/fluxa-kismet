# ADR 0022: Scientific contract for mobilization and multigroup state

- Status: Accepted; refines ADRs 0020 and 0021
- Date: 2026-08-09

## Context

ADRs 0020 and 0021 establish the correct qualitative boundary, but qualitative
plausibility is not enough to implement causal state. The model needs explicit
units, conservation identities, falsifiable transitions, distinct observations
from latent variables, and literature appropriate to each mechanism.

Collective-action research distinguishes disposition from participation.
Granovetter shows that outcomes depend on the distribution of individual
thresholds, not only an average attitude. McAdam finds that high-cost
participation combines motivation with organizational affiliations, prior
activity, and ties to participants. McAdam and Paulsen further show that people
are embedded in multiple relations that may exert conflicting pressures.
Gould's Paris Commune analysis finds that organizational and pre-existing
informal networks interact in mobilization and that reducing relational
structure to individual tie counts loses multiplex information.

Network research also rejects one ally/enemy scalar. Cartwright and Harary
provide signed-network structure, while Szell, Lambiotte, and Thurner observe
distinct positive and negative relation layers, different reciprocity and
clustering, overlap between layers, and different roles for the same actors.
Kivela et al. provide the general multilayer representation. Coalition research
shows that multilateral alignment depends on relative power, outside options,
bargaining, and exclusion rather than pair affinity alone.

## Decision

### 1. Provenance and political organization are different dimensions

The conserved demographic population remains `P[g,c,t]`. A provenance group
does not turn into a faction. For a particular political episode `e`, mutually
exclusive primary stances partition every group/cell population:

```text
P[g,c,t] = U[g,c,e,t]
           + sum_q M[g,c,q,e,t]

U >= 0
M >= 0
```

`U` is uncommitted membership and `M` is committed membership in coalition or
faction `q`. Transfers between `U` and `M`, or between two `M` states, conserve
people exactly. Provenance remains attached to every member. Secondary social
or organizational affiliations may overlap, but they are exposure/network
state and must not be added as population.

### 2. Group relations are directed and multilayer

For ordered groups `(g,h)` and domain `d`, the authoritative relation tensor
must distinguish:

```text
E[g,h,d] = observed exposure/contact
C[g,h,d] = cooperative relation stock
R[g,h,d] = rival relation stock
```

`C` and `R` are separately bounded and are not complements. Trade cooperation,
political rivalry, ritual participation, information exchange, military threat,
and extraction occupy distinct layers. Direction matters because dependence,
trust, extraction, and threat need not be reciprocal.

### 3. Neutrality is episode-relative, not a missing edge

The earlier shorthand `neutrality(g,h,d)` in ADR 0021 is insufficient and is
superseded. Isenção/nonalignment is an explicit stance `N[g,q,e,t]` toward a
salient coalition or action episode. It is observable only if the group had
adequate exposure and a real opportunity or demand to align.

```text
no observation/contact       -> unknown or unexposed
observed opportunity + delay -> undecided
observed opportunity + choice not to align -> neutral/nonaligned
```

Neutrality therefore cannot be inferred from `C=0`, `R=0`, or absence of a
record. Its future state should retain motive/context such as indifference,
mediation, hedging, constraint, or deliberate abstention when evidence permits;
Sentinel may classify these effects later without the engine hardcoding a
historical label.

### 4. Mobilization is a staged hazard, not a hard threshold

The engine must preserve at least these distinct quantities:

```text
G = latent grievance
X = expressed dissent / visible support
O = organizational and network reach
Q = resources and logistical capacity
W = political opportunity
K = perceived cost, risk, and repression
H = heterogeneous participation-threshold distribution
```

Mobilization readiness may later use a monotone hazard family such as:

```text
lambda_mob = lambda_0 * F(G, X, O, Q, W, H) * A(K)
p_mob = 1 - exp(-lambda_mob * dt)
```

This is a model family, not yet a calibrated FK formula. `F` must increase with
its enabling inputs, `A` must remain bounded and non-increasing in perceived
cost, and the distribution `H` must remain observable in sensitivity analysis.
No single mean-grievance cutoff may create collective action.

### 5. Coalition/fission requires multigroup state

A coalition is an episode-level multigroup object with a membership vector,
shared action capacity, objectives/effects inferred later by Sentinel, and
outside options. It is not the average of pairwise relations. Fission can be
evaluated only after organization, resource, opportunity, and stance state
exists. If realized, it transfers integer members under the conservation
identity above; it never spawns population.

## Required validation before causal activation

- Exact cell, group, and world population conservation across every transfer.
- Same-seed ablations for grievance, network reach, resources, opportunity,
  repression, and coalition consumers.
- Property tests: no contact is not neutrality; high grievance alone cannot
  guarantee mobilization; zero organization or zero membership prevents
  factional action; cooperation and rivalry may coexist across layers.
- Sensitivity over distributions of thresholds, not only their means.
- Parameter status labels and provenance for every coefficient.
- Historical out-of-sample evaluation; no single case may calibrate and
  validate the same parameter set.

## Consequences

- M9.0 group conservation is the correct prerequisite but not a mobilization
  model by itself.
- ADR 0020's causal sequence is retained and made measurable.
- ADR 0021's multilayer relations are retained, while dyadic neutrality is
  replaced by explicit episode-relative stance.
- Implementation must begin with relation/exposure and stance schemas, not a
  rebel-spawn rule.

## References

- Granovetter, “Threshold Models of Collective Behavior”:
  https://doi.org/10.1086/226707
- McAdam, “Recruitment to High-Risk Activism”:
  https://doi.org/10.1086/228463
- McAdam and Paulsen, “Specifying the Relationship Between Social Ties and
  Activism”: https://doi.org/10.1086/230319
- Gould, “Multiple Networks and Mobilization in the Paris Commune, 1871”:
  https://doi.org/10.2307/2096251
- Chwe, “Structure and Strategy in Collective Action”:
  https://doi.org/10.1086/210269
- Cartwright and Harary, “Structural Balance”:
  https://doi.org/10.1037/h0046049
- Szell, Lambiotte, and Thurner, “Multirelational Organization of Large-scale
  Social Networks”: https://doi.org/10.1073/pnas.1004008107
- Kivela et al., “Multilayer Networks”:
  https://doi.org/10.1093/comnet/cnu016
- Caplow, “A Theory of Coalitions in the Triad”:
  https://doi.org/10.2307/2088718
- Riedl and Okada, “Inefficiency and Social Exclusion in a Coalition Formation
  Game”: https://doi.org/10.1016/j.geb.2004.02.006

