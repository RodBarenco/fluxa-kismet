# ADR 0046 — Checkpoint-First Validation and Active-Cell Accounting

- Status: Accepted
- Date: 2026-08-12
- Deciders: FK core
- Supersedes: none; complements ADR 0032, 0036, 0041-0045
- Related: `FK_CAUSAL_SPATIAL_SCALE_PERCOLATION_BATCH_VALIDATION.md`, `FK_SPATIAL_SCALE_ACTIVE_CELLS_AND_VALIDATION_CHECKPOINTS.md`, `MATHEMATICAL_FAST_FORWARD_FEASIBILITY.md`

## Context

O FK M13.4 executa 100 anos regionais (~1080 células) em ~28s ainda percorrendo `|V|` full-grid, sem distinção operacional entre `ACTIVE` / `FRONTIER` / `DORMANT`. Extrapolar esse custo para uma Terra global por `|V|` é incorreto; o custo relevante é `|A|+|F|+|E|`. Ao mesmo tempo, validar/calibrar por forecasts independentes repete prefixos temporais (127.500→5.000 anos para 100..5000, ganho 25.5x) e avaliar Sentinels em trajetória única produz overfitting.

`MATHEMATICAL_FAST_FORWARD_FEASIBILITY.md` prova que não existe fast-forward sublinear genérico exato para o engine completo atual (draws endereçados por tick, thresholds, clamps, stochastic rounding, topologia). O ganho honesto disponível é shared-prefix checkpoints, não salto matemático.

## Decision

1. **Checkpoint-first como caminho canônico de validação.** Uma única trajetória causal `X_{t+1}=F_t(X_t,U_t)` produz checkpoints observacionais em `C = C_regular ∪ C_event`, com cadência basal `100 anos`. Checkpoints são projeção de observação (população, assentamentos, urban fraction, food, trade, sentinel scores, checksums) — não cópia completa do estado causal. Full causal checkpoint para replay/branching permanece mecanismo separado.

2. **Shared-prefix obrigatório.** Para horizontes `n1..nq` da mesma origem, executar `max(n_i)` transições uma vez e materializar cada checkpoint ordenado. `S_prefix = sum(n_i)/max(n_i)` (6.5x para 100..1200, 25.5x para 100..5000). Forecasts independentes são proibidos como baseline de calibração.

3. **Active-cell accounting como observável on-demand, fora do hot path nesta rodada.** Definir:
   - `ACTIVE` = célula com população total >0 (primeira resolução; estoque/conectividade entram em resolução futura)
   - `FRONTIER` = `V\A` com vizinho Chebyshev ≤1 que é ACTIVE (proxy barato para alcançabilidade imediata)
   - `DORMANT = V\(A∪F)`
   - `active_edges` = mobility edges com ambas pontas em `A`
   Expor via nova operação C ABI read-only `52` (layout 1): `[tick, active, frontier, dormant, total, active_edges, frontier_edges]`. Cálculo é on-demand, determinístico, `O(|V|^2)` aceitável para 1080 células; não altera transição causal nem RNG.

4. **Batch como unidade de validação.** `B(θ) = {X^(1)..X^(N)}` sob mesmo `θ`, seeds variadas. Sentinels produzem por trajetória `S∈{STRONG,PARTIAL,NO_MATCH}` e `T∈{TOO_EARLY,PLAUSIBLE,TOO_LATE}`; validação usa distribuições `p_strong, p_partial, P(τ_S)`, não binário isolado. Thresholds `φ` são ajustados sobre distribuição `Z_S`, separados de parâmetros causais `θ` (`θ→P_θ(X)→R_φ(X)`, nunca `S_target→P_θ`).

5. **Versionamento.** Engine `0.27.0→0.28.0`, protocolo `0.28.0→0.29.0`, nova operação 52, sem mudança de schema de World Pack nesta rodada.

## Consequences

- Calibração passa a ser `WORLD PACK → θ → BATCH(N) → CHECKPOINTS → OBSERVADORES → DISTRIBUIÇÕES → L(θ)`, eliminando trabalho duplicado sem alegar fast-forward.
- Benchmarks futuros reportam `ns/active-cell/phase` e `ns/edge`, permitindo gate de viabilidade honesto para 150k active cells antes de decidir entre otimização, regionalização ou janela temporal curta (prioridade: tentar Opção 3 antes de 1, e 1 antes de 2 — docs §21).
- Próxima rodada poderá mover `DORMANT` para fora do hot path e introduzir active-sets por subsistema, com teste de equivalência full-grid vs active-set.
- Risco mitigado: checkpoint ≠ fast-forward; DORMANT ≠ LOD aproximado — célula sem causa não é simulada com menor qualidade, é simplesmente não visitada.

## Alternatives Rejected

- `F^N` compacto genérico agora: rejeitado por falta de prova (ver FEASIBILITY §3).
- Remover DORMANT do hot path já nesta rodada: rejeitado — requer prova de equivalência ainda não produzida.
- Copiar buffers completos a cada checkpoint: rejeitado — custo de materialização desnecessário para calibração.
