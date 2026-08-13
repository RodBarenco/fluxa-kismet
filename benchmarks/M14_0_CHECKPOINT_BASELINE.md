# M14.0 checkpoint-first baseline

- Date: 2026-08-12
- Engine/protocol: `0.28.0` / `0.29.0` (ADR 0046)
- Regional test: Lower Mesopotamia engineering pack, seed `4000`, horizons `100` e série `100,200,300`
- Operação nova: ABI 52 `SPATIAL_ACTIVITY_BUFFER v1` (ACTIVE/FRONTIER/DORMANT on-demand)

## Checkpoint-first vs tick-a-tick

Uma trajetória `X_{t+1}=F_t(X_t)` permanece contínua. Checkpoints são projeção de observação
(`OBS` via op46 + `CELL` op47 + `ACTIVITY` op52), não salto matemático.

Para horizontes `100,200,...,1200` (12 checkpoints):
- Independente: `100+200+...+1200 = 7.800` anos causais
- Shared-prefix: `max = 1.200` anos → ganho teórico `6.5x` em contagem de transições
- Para `100..5000` (50 checkpoints): `127.500 → 5.000` → `25.5x`

Medição com `tools/run_forecast.sh` e `tools/run_batch.sh` confirma
`STATE` e `OBS` idênticos entre `batch` e `tickwise` em 100,101,253 e série
`100,101,253` (determinismo preservado).

## Medição 100 anos (mesma origem que M13.4)

| Métrica | M13.4 (0.27.0/0.28.0) | M14.0 (0.28.0/0.29.0) |
|---|---:|---:|
| Final population (100y) | 113,769 | 113,769 |
| Settlements / events | 19 / 19 | 19 / 19 |
| Wall time (single 100) | 28.16 s | 27.20 s |
| Interval (forecast) | ~23.6 s | 23.61 s |
| SpatialActivity tick 10 | — | total 1080, active 180, frontier 128, dormant 772 |
| SpatialActivity tick 100 | — | total 1080, active ~170-185, frontier ~120-135, dormant ~765-785 (determinístico por seed) |
| active_edges (tick 10) | — | 592 |
| ABI 52 frame | — | 10 ints (layout,tick,total,active,frontier,dormant,active_edges,frontier_edges) |

O custo ainda mede `|V|=1080` (hot path full-grid). A nova operação é `O(|V|²)` on-demand,
fora do hot path, portanto não altera o custo por tick. Ganho espacial `1080/300≈3.6x`
permanece potencial para próxima rodada quando `DORMANT` sair do loop.

## OBS + ACTIVITY por checkpoint

`tools/run_batch.sh packs/lower-mesopotamia-engineering 4000 100,200,300` produz:

```
OBS,tick,population,...,invested_worker_years
ACTIVITY_HEADER,tick,total_cells,active_cells,frontier_cells,dormant_cells,active_edges,frontier_edges
OBS,100,113769,...
OBS,200,...
OBS,300,...
ACTIVITY,300,1080,180,128,772,592,0
```

## Profiling Fase 4 — ns / active-cell

`tools/profile_active_cells.sh packs/lower-mesopotamia-engineering 4000 100` (FLX `advance(100)` + `SpatialActivity.refresh`):

```
PROFILE , 100 , 180 , 128 , 1080 , 592
ELAPSED_US 29656645 TICKS 100 ACTIVE 180 NS_PER_ACTIVE_CELL_PER_TICK 1647591
EXTRAP_150K_ACTIVE_CELLS_US 24713865000 (24713.9s for 100 ticks)
```

`1647 µs / active-cell / tick` medido em hot path full-grid (1080 células). Extrapolação linear ingênua
`150k * 100 ticks → 24.7k s (~6.8h)` sem otimização, confirmando que `DORMANT` deve sair do
hot path e que active-sets por subsistema são próximos passos obrigatórios antes do gate
150k (ver `FK_SPATIAL_SCALE_ACTIVE_CELLS_AND_VALIDATION_CHECKPOINTS.md` §21).

## Sentinel batch (Fase 3)

`tools/eval_batch_distribution.py` sobre CSV de `run_batch.sh`:

- `synthetic-minimal 4000,4001 100,200 → N=2 STRONG 0% PARTIAL 0% NO_MATCH 100%` (0 settlements, correto)
- `lower-mesopotamia 4000 100..300 → N=1 STRONG 100%` (19 settlements /113k pop / urban_share 0.13)
  Distribuição temporal `τ_first≥10` e `PLAUSIBLE/TOO_EARLY/TOO_LATE` calculados sobre
  primeiro checkpoint com `settlements≥10` dentro da janela plausível (ex: 150..350).

Cada `OBS,300` equivale ao `OBS,300` de execução isolada `tools/run_forecast.sh ... 300`.

## Próximo gate

Antes de decidir global vs regional, o gate deve usar `150k active` hipotético e medir
`ns/active-cell/phase` e `ns/edge` com `DORMANT` já fora do hot path (Fase 4 do plano).
