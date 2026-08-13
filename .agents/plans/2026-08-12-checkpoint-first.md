# Plano — Rodada Checkpoint-First (M13.5 / M14.0)

Data: 2026-08-12
Base: FK M13.4 (engine 0.27.0 / protocolo 0.28.0), World Pack sintético lower-mesopotamia-engineering (1080 células), `docs/FLUXA_GUIDE.md`, `docs/STDLIB.md`, `docs/fluxa_spec_v16.md`, `FK_CAUSAL_SPATIAL_SCALE_PERCOLATION_BATCH_VALIDATION.md`, `FK_SPATIAL_SCALE_ACTIVE_CELLS_AND_VALIDATION_CHECKPOINTS.md`

## Goal

Migrar a estratégia de validação/calibração do FK de "ticks ano a ano" para **checkpoints compartilhados + batches**, sem introduzir fast-forward matemático falso, e instrumentar a base para medir custo por célula causalmente ativa (ACTIVE/FRONTIER/DORMANT) — preparando o gate de viabilidade global/regional.

## Success Criteria

- Uma única trajetória causal produz N checkpoints (ex: 100,200,...,5000) com `C = max(horizons)` transições, não `sum(horizons)` — ganho 25.5x validado para 100..5000 (ou 6.5x para 100..1200).
- Checkpoints são **observação discreta** sobre simulação contínua: `X_{t+1}=F_t(X_t,U_t)` segue intacta; checkpoint não salta ticks nem altera RNG endereçado por tick/coordenada.
- Batch de seeds produz distribuição de Sentinels (`STRONG/PARTIAL/NO_MATCH` + `TOO_EARLY/PLAUSIBLE/TOO_LATE`) — não binário por trajetória isolada.
- Novo ADR aceito e novo benchmark registrado em `benchmarks/` com custo por fase/célula-ativa.
- `tests/run_all.sh` + `tests/run_forecast_equivalence.sh` + `tests/run_bench.sh` + `tests/run_cabi.sh` continuam verdes; determinismo cross-process preservado.

## Context And Current Facts

- Já existe `tools/fk_forecast.c` + `tools/run_forecast.sh` com `parse_horizons` ordenado, `branch_open` (ops 13→2→3), e emissão `OBS`/`CELL`/`TERRAIN`/`GROUP` via ops 15/42/46/47. `tools/run_mesopotamia_centuries.sh` já executa `100,200,...,1200` em uma única passagem (7800→1200, 6.5x) e filtra `OBS_HEADER|OBS`.
- Último baseline: `benchmarks/M13_4_PLACE_USE_BASELINE.md` — 28.16s/100 anos/1080 células, 19 settlements, ABI 51 v5 (1473B @ 14075/s). Custo ainda mede `|V|` (full-grid), não `|A|+|F|`.
- `MATHEMATICAL_FAST_FORWARD_FEASIBILITY.md` prova que não há fast-forward sublinear genérico exato hoje (draws por tick, thresholds, clamps, stochastic rounding). Shared-prefix é a aceleração honesta disponível.
- `src/cabi/fluxa_cabi.h` (C ABI v1) é o contrato: `fluxa_cabi_exchange` determinístico; forecast é branch descartável que não muta sessão interativa (ADR 0036).
- `fluxa.toml` declara libs explícitas (`std.math`, `std.json`, `std.cabi`, etc.) — sem declaração, `import std` falha. `FLUXA_GUIDE.md` §2-7: ownership único, sem global, `prst` persiste, `dyn` nunca como campo de Block, `danger{}` + `if err != nil` obrigatório para IO.
- ADRs até 0045; próximo número é 0046. Benchmarks M13_1..M13_4 já ocupam o histórico.

## Constraints And Non-goals

- **Constraints:** (a) toda adição exige ADR + bench (regra do projeto); (b) Fluxa: passar tudo por parâmetro, `prst dyn` só dentro de método se precisar persistir cursor, `danger` para IO; (c) Sentinels são observadores — nunca alteram `P_θ(X)`; (d) não navegar fora da raiz.
- **Non-goals nesta rodada:** (1) não implementar active-set por subsistema completo nem kernels nativos/SIMD/GPU; (2) não criar Earth Pack global; (3) não provar fast-forward certificado; (4) não introduzir LOD que degrade fidelidade — DORMANT = custo zero por ausência de causa, não por aproximação.

## Key Decisions

1. **Checkpoint-first sem fast-forward** — Recomendado: reutilizar e estender o shared-prefix já existente em `fk_forecast.c` como infraestrutura oficial de checkpoint (operações 46/47 + nova op 52 leve para métricas de atividade). Rejeitado: tentar `F^N` compacto agora — inviável por `MATHEMATICAL_FAST_FORWARD_FEASIBILITY` §3.
2. **Observation snapshot vs full state copy** — Checkpoint de calibração armazena projeção (população, assentamentos, urban fraction, food, trade, sentinel scores, checksums) não buffer completo. Full checkpoint causal só quando precisar replay/branching. Evita copiar 1080 células × buffers gigantes a cada 100 anos.
3. **Active-cell como métrica observada primeiro, otimização depois** — Nesta rodada: expor `active_cells / frontier_cells / dormant_cells / active_edges` por tick via ABI de leitura (sem ainda tirar DORMANT do hot path). Próxima rodada usa esses números para provar `C ∝ |A|+|F|+|E|` e só então desliga DORMANT do loop. Rejeitado: remover DORMANT já agora sem equivalência — arriscaria divergência silenciosa.
4. **Batch como unidade de validação** — Calibração consome `B(θ) = {X^(1)..X^(N)}` com N=30/100/500 conforme objetivo (smoke → release). Thresholds de Sentinel (`φ`) ajustados sobre distribuição `Z_S`, nunca sobre seed única.
5. **ADR único + bench único nesta rodada** — ADR 0046: "Checkpoint-First Validation and Active-Cell Accounting". Bench `M14_0_CHECKPOINT_BASELINE.md` (ou `M13_5`). Rejeitado: múltiplos ADRs fragmentados — perderia rastreabilidade do gate.

## Recommended Approach

Estender o pipeline existente (forecast branch → checkpoints ordenados → observadores) para ser o **caminho canônico** de calibração, e adicionar contabilidade de atividade espacial como observável.

```
WORLD PACK → θ (causal) → BATCH(N seeds) → trajetória única por seed → CHECKPOINTS (100,200,...,5000) → OBSERVADORES (pop, settlement, sentinel φ) → DISTRIBUIÇÕES → L(θ) + p_strong/p_partial
```

- Reuso: `std.cabi` + `std.json2` para World Packs, `std.math` para métricas, `std.time`/`std.crypto` se precisar fingerprint adicional. Declarar qualquer nova lib em `fluxa.toml`.
- Fluxa: novo módulo `fk_checkpoint` (ou extensão de `fk_session`/`fk_snapshot`) com métodos que recebem explicitamente `world, session, tick` — sem global. IO de bench/CSV dentro de `danger{}` em método de Block.
- C ABI: nova operação read-only (ex: 52) que retorna `[active, frontier, dormant, edges, per-phase ns]` — sem mutar estado, determinística, validada por `fluxa_cabi_value_count`.

## Work Plan

**Fase 1 — ADR 0046 + Instrumentação de atividade (sem mudar hot path)**
- Arquivos: `adr/0046-checkpoint-first-active-accounting.md`, `packs/` (nenhuma mudança de schema nesta fase), `src/cabi/fluxa_cabi.h` (doc), `cabi.flx` (dispatcher), `fk_checkpoint.flx` (novo) ou `fk_status.flx`.
- Tarefas: definir `ACTIVE = pop|settlement|rota|recurso|evento|estoque com efeito causal next-tick`; `FRONTIER = V\A alcançável por E_t + Φ=1`; expor contadores por tick; manter loop full-grid para equivalência bit-a-bit.
- Depende de: leitura de `docs/FORMULAS.md` para mapear condições Φ/Ψ reais.

**Fase 2 — Checkpoint observation contract**
- Arquivos: `tools/fk_forecast.c` (adicionar emissão de checkpoint leve + validação de ordenação), `tools/run_batch.sh` (novo), `src/fk_protocol` (op 52), `benchmarks/M14_0_CHECKPOINT_BASELINE.md`.
- Tarefas: formalizar `C_regular={100,200,...} ∪ C_event` com cadência basal 100 anos; definir payload mínimo de checkpoint (31 ints de op46 + 17×rows de op47 + 5 novos contadores); garantir `horizons` ordenados e deduplicados; teste de equivalência `tickwise == shared-prefix` em 100,101,253.
- Validação: `tests/run_forecast_equivalence.sh` estendido para 5000 com 50 checkpoints.

**Fase 3 — Batch runner + Sentinel distribution**
- Arquivos: `tools/run_batch.sh`, `packs/lower-mesopotamia-engineering`, `docs/FK_HISTORICAL_SENTINEL_VALIDATION.md` (referência).
- Tarefas: runner `seed-list × horizons` → CSV `OBS` + `SENTINEL` (STRONG/PARTIAL/NO_MATCH, TOO_EARLY/PLAUSIBLE/TOO_LATE); calcular `p_strong`, `p_partial`, `median(τ)`, IQR; separar `θ` (causal) de `φ` (observer) — `φ` nunca alimenta `F_t`.
- Tamanho: N=30 para PR, N=100 para bench, N=500 para gate (não bloquear PR inicial).

**Fase 4 — Profiling por fase + bench gate**
- Arquivos: `tests/cabi_bench.c`, `benchmarks/M14_0_CHECKPOINT_BASELINE.md`, `docs/RUNTIME_ARCHITECTURE_AND_PERFORMANCE.md`.
- Tarefas: registrar por tick `phase, wall_time, active, frontier, edges, groups, settlements, polities, relations`; derivar `ns/active-cell/phase`, `ns/edge`; comparar `1080/300 ≈3.6x` teórico vs medido; documentar que custo atual ≠ constante física.
- Gate: se `150k active` extrapolado > orçamento, recomendar Opção 1 (regional) antes de Opção 2 (janela curta) — conforme docs §21.

Dependências: 1→2→3→4 linear; 3 pode iniciar após esqueleto de 2.

## Validation Plan

- `tests/run_all.sh` — suite causal completa (30+ `.flx` + determinismo cross-process).
- `tests/run_forecast_equivalence.sh` — batch vs tickwise em 100,101,253 e 100..5000 shared-prefix.
- `tests/run_cabi.sh` + `tests/cabi_bench.c` — ABI frame, `fluxa_cabi_value_count`, `1473B` layout v5 não regredir >10% sem justificativa.
- `tools/run_forecast.sh packs/lower-mesopotamia-engineering 4000 100,200,300 --spatial` — validar `CELL` rows e `TERRAIN`.
- Novo: `tools/run_batch.sh packs/lower-mesopotamia-engineering 4000 100,200,300 --seeds 1,2,3,4,5` — saída CSV com `OBS` + contadores active/frontier; `rg "^OBS"` passa.
- Bench: `tests/run_bench.sh` → `benchmarks/M14_0_CHECKPOINT_BASELINE.md` com `wall time 100y`, `profiled session time`, `RSS`, `ns/active-cell`, `active/frontier/dormant` médio.
- Manual: `python3 tools/plot_mesopotamia_live.py --headless --save-dir /tmp/fk-checkpoints` ainda renderiza heatmap a partir de ops 46/47 após checkpoints.

Maior risco de validação: equivalência shared-prefix vs tickwise em 253/5000 ticks — falha aqui bloqueia release.

## Risks / Rollback

- **Risco:** confundir checkpoint com fast-forward e tentar pular ticks. Mitigação: ADR proíbe `F^N` sem prova; `MATHEMATICAL_FAST_FORWARD_FEASIBILITY` §4.1 como critério.
- **Risco:** expor `active` e já otimizar hot path sem prova → divergência silenciosa. Mitigação: Fase 1 só observa; Fase 4 só mede; otimização real fica para rodada seguinte com teste de equivalência full-grid vs active-set.
- **Risco:** custo por célula-ativa variar com densidade de grafo → extrapolação linear 150k engana. Mitigação: bench com `sparse/medium/dense` e reporte por `ns/edge` e `ns/settlement`.
- **Rollback:** remover op 52 e `fk_checkpoint.flx`; voltar a `run_mesopotamia_centuries.sh` como antes; benchmarks M13.4 permanecem como baseline. Nenhuma mudança de schema de World Pack nesta rodada.

## Open Questions

- Nome da versão: `M13.5` (checkpoint instrumentação) vs `M14.0` (gate checkpoint-first)? Proposta: `M14.0` se ADR incluir contabilidade active-cell; caso prefira rodada menor, `M13.5`.
- `C_event` inicial: definir 1-2 janelas sentinela (ex: Uruk-like) já nesta rodada ou deixar para calibração seguinte? Proposta: incluir Uruk-like como exemplo de `C_event` mas sem calibrar threshold.
- Payload do checkpoint: incluir `GROUP` (op42) por padrão ou sob flag `--groups` para não inflar bench?
