# Plano — Matriz de testes percolados fora da Mesopotâmia (economia real)

Data: 2026-08-12
Base: ADR 0046/0047, `SpatialActivity` (op52), `tools/run_batch.sh`, `tools/profile_active_cells.sh`, `FK_*PERCOLATION*.md` §2-5, `FK_SPATIAL_SCALE_*.md` §21

## Goal

Ter noção real da economia percolada — medir `C ∝ |A|+|F|+|E|` e validar que `A/F/D` emerge via percolação causal (`D→F` por `E_t` + `Φ`, `F→A` por `Ψ`), não apenas por população da Mesopotâmia.

## Success Criteria

* 3-4 packs sintéticos percolados fora da Mesopotâmia cobrindo topologias distintas, cada um com `N≥30` seeds e horizons compartilhados, produzindo `OBS` + `ACTIVITY` sem `STATE` divergence vs `full-grid`.
* Gate de equivalência `full-grid == active-set` (STATE/OBS diff zero) em 100,101,253 e série 100,200,300 para cada pack.
* Métrica `ns/active-cell/tick` e `ns/edge/tick` por fase, comparável entre packs, permitindo extrapolação honesta para `150k` sem usar `|V|`.

## Context And Current Facts

* `synthetic-minimal` 6 células (3x2, 10 edges, 2 pops) e `lower-mesopotamia` 1080 células já provam `ACTIVE 3/6` e `180/128/772` mas ambos usam vizinhança Chebyshev, não `E_t` percolada.
* `FK_CAUSAL_SPATIAL_SCALE` define `F_t = { j∈V\A_t | ∃i∈A_t:(i,j)∈E_t ∧ Φ=1 }` e `A_{t+1}={j∈F_t|Ψ=1}`; percolação não é `invasion percolation` clássica, mas estrutura análoga.
* `SpatialActivity.refresh(tick)` atual é Chebyshev; `E_t` (mobility edges, custo generalizado) ainda não é usado para `F_t`.
* `Session.advance` já chama `refresh` por tick; hot path ainda full-grid (2 skips revertidos por forward-reference), `ns/active-cell` medido `1647µs` em 1080.

## Constraints And Non-goals

* Fluxa: `prst`/`dyn`/`danger` conforme `FLUXA_GUIDE`; `dyn` nunca como Block field; `std.cabi`/`std.json2` requer `[libs]`.
* Não alterar `World Pack` real mesopotâmico; fixtures percolados são sintéticos e versionados (`packs/percolation-*`).
* Não alegar fast-forward; checkpoints são observação, não salto.
* Non-goal: Terra global 150k nesta rodada — apenas fixtures 50-1000 células para medir economia.

## Key Decisions

1. **Packs sintéticos dedicados vs reutilizar mesopotâmia:** criar `percolation-*` (50-100 células) — rejeitado reutilizar só mesopotâmia porque sua topologia é densa e mascara `DORMANT` esparso.
2. **F_t por `E_t` vs Chebyshev:** migrar `is_neighbor_active` de Chebyshev para `mobility_edge` (`E_t`) + `Φ` habitável/custo — rejeitado manter Chebyshev porque não testa percolação via rotas.
3. **Ticks curtos (50) + médios (500) vs só 100:** incluir 50 (percolação inicial), 100,250,500,1000 para ver `|A|+|F|` crescer com história — rejeitado só 100 porque percolação é dinâmica.
4. **N=30 vs N=5:** N=30 por pack para distribuição `p_strong` e `|A|` estável, N=5 smoke — rejeitado N=5 isolado para gate.

## Recommended Approach

Construir 3 fixtures `packs/percolation-*` com `generate_percolation.py`:

* **A. Corredor linear** `10×5=50` células, 1D `E_t` cadeia + 2 atalhos → testa `F` linear e `DORMANT` dominante.
* **B. Arquipélago** `8×8=64` células, 3 clusters conectados por 2 pontes de alto custo → testa `Φ` custo.
* **C. Malha esparsa** `10×10=100` células, `E_t` aleatória esparsa `~1.5*|V|` → testa `E_t` dominante.

Cada fixture com `A0=1-2` células povoadas, resto `DORMANT`, recursos e habitabilidade variados para `Φ`. `SpatialActivity` passa a computar `F_t` via `mobility_edge` (e fallback Chebyshev quando `E_t` vazio) e expor `active_slots/frontier_slots`.

## Work Plan

**PR1 — Fixtures percolados**
* `tools/generate_percolation.py` + `packs/percolation-corridor|archipelago|sparse/{manifest,world}.json` (schema 7, `budget` explícito, `data_hash` blake2b).
* `static/fk_simulation.flx` — mover `Block SpatialActivity` antes de `Groups` (resolver forward ref) + trocar `is_neighbor_active` para loop sobre `mobility_edge_count` + `Φ` (`land>0 && cultivable>0 && cost<2500`).

**PR2 — Matriz de execução e gates**
* `tools/run_batch.sh` já suporta `world,seed_list,horizons`; estender `tools/eval_batch_distribution.py` para ler `ACTIVITY` e computar `|A|/|F|/|D|` mediana/IQR por tick.
* `tools/profile_active_cells.sh` estendido para `--phase` (simulation, groups, hydrology) via `SessionProfiler`.

**PR3 — Validação e bench**
* `tests/percolation_active_cells.flx` — `D→F` após `transfer_migration`/`route`, `F→A` após ocupação, `DORMANT` não visita `allocate_demography`.
* `benchmarks/PERCOLATION_BASELINE.md` com tabela `pack | N | ticks | |A| |F| |D| |E| ns/active-cell | wall`.

Dependências: PR1 → PR2 → PR3.

## Validation Plan

* `timeout 120 bash tools/run_batch.sh packs/percolation-corridor 4000,4001,4002 50,100,250 > /tmp/p.csv && grep ACTIVE /tmp/p.csv` — `|A|+|F| << 50` em 50, cresce em 250.
* `tools/run_forecast.sh packs/percolation-* 918273 100` vs `--tickwise` → `grep ^STATE` diff zero; série `100,101,253` diff zero.
* `timeout 60 bash tools/profile_active_cells.sh packs/percolation-corridor 4000 100` → `NS_PER_ACTIVE_CELL` comparável entre packs (±20%).
* `python3 tools/eval_batch_distribution.py /tmp/p.csv --sentinel percolation` → `p_strong` estável N=30.
* `tests/percolation_active_cells.flx` via `run_fluxa_checked.sh` → `PASS`.

Maior risco: `Φ` custo mal calibrado → `F` vazio ou `F==V`; mitigado por 3 topologias e `land/cost` explícitos.

## Risks / Rollback

* Risco: `E_t` esparso demais → `DORMANT` nunca ativa, `|A|` estagna — ajustar `Φ` em fixture, não no motor.
* Risco: forward ref reintroduz `undefined identifier SpatialActivity` — resolver movendo Block.
* Rollback: remover `packs/percolation-*` e reverter `SpatialActivity` para Chebyshev; `full-grid` permanece.

## Open Questions

* `Φ` deve incluir `river/flood` e `institution` ou só `land/cost` na 1ª resolução? Proposta: só `land/cost` + `mobility_connected`.
* Ticks 1000 em `archipelago` cabem em 120s? Se não, reduzir para 500.
