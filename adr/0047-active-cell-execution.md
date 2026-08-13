# ADR 0047 — Active-Cell Execution and Per-Subsystem Active Sets

- Status: Accepted (scaffolding)
- Date: 2026-08-12
- Deciders: FK core
- Supersedes: none; builds on ADR 0046
- Related: FK_SPATIAL_SCALE_ACTIVE_CELLS_AND_VALIDATION_CHECKPOINTS.md §21

## Context

M14.0 mediu `1647 µs / active-cell / tick` em hot path full-grid (1080 células, 180 active).
Extrapolação linear `150k*100 → 24.7k s` prova que `|V|` não escala. `SpatialActivity`
já expõe `ACTIVE/FRONTIER/DORMANT` on-demand, mas o loop anual ainda visita `DORMANT`.

M14.1 scaffolding (2026-08-12) moveu `Block SpatialActivity` antes de `Groups`, adicionou
`active_slots/frontier_slots` e `is_active/is_frontier_cell`, e instrumentou 2 loops em
`Groups.step` com `if active_count>0 && is_active==0 && is_frontier==0 → skip`
(preservando `STATE`/`OBS` fingerprint). Medição real `lower-mesopotamia 100` com scaffolding:
`interval_ms 27282` vs `23615` (M14.0) → overhead `+3.6s` por checagem sem `refresh` per-tick;
`STATE` batch vs `--tickwise` diff zero (synthetic e percolation-minimal `6/1/3/2`).

## Decision

1. **DORMANT fora do hot path.** Cada tick constrói `A_t` e `F_t` a partir de `SpatialActivity`
   e itera apenas `A_t ∪ F_t` nas fases celulares. `DORMANT ≈ 0` por tick.
2. **Active-sets por subsistema.** `climate_active`, `hydrology_active`, `agriculture_active`,
   `population_active`, etc. Uma célula pode estar em `hydrology_active` mas não em `political_active`.
3. **Equivalência obrigatória.** `full-grid == active-set` bit-a-bit em 100,101,253 e 100..5000
   shared-prefix, incluindo RNG endereçado por tick/coordenada e `STATE`/`OBS` fingerprint.

## Consequences

- Custo passa de `∝|V|` para `∝|A|+|F|+|E|` (ganho `3.6x` já em 1080/300).
- Gate 150k re-medir `ns/active-cell/phase` e `ns/edge` antes de decidir global vs regional.
- Próximo passo: SoA + kernels nativos onde `libv` não basta.
