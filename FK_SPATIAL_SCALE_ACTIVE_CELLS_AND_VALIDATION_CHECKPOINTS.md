# Fluxa Kismet — Escala Espacial, Células Ativas e Checkpoints de Validação

- Data: 2026-08-10
- Status: decisão arquitetural / análise de viabilidade
- Escopo: desempenho espacial, escala regional/global e estratégia de validação temporal
- Projeto: Fluxa Kismet (FK)

---

## 1. Contexto

O Fluxa Kismet foi concebido como um motor causal capaz de simular sociedades ao longo de milhares de anos, preservando determinismo, causalidade, conservação e emergência histórica. O objetivo de longo prazo continua sendo permitir World Packs extensos, incluindo uma Terra canônica aproximadamente de 4000 a.C. até 1650 d.C., sem transformar a história em um roteiro fixo.

Os benchmarks atuais, porém, estão concentrados no World Pack de engenharia da Baixa Mesopotâmia. Esse pack possui grade `36 x 30`, totalizando `1.080` células, e foi construído como fixture sintético de engenharia, não como reconstrução GIS histórica. Seu objetivo é testar capacidade regional, conservação, mobilidade, formação de assentamentos, clima, extremos, hidrologia, provisionamento e demais fases já implementadas.

O benchmark recente de M13.4 executou aproximadamente 100 anos em cerca de 28 segundos. Esse número é importante, mas precisa ser interpretado corretamente: a implementação atual ainda não possui um marcador espacial de atividade capaz de excluir automaticamente do hot path as células sem participação causal relevante.

Portanto, no estado atual, o benchmark de `1.080` células mede uma execução espacial mais ampla do que a necessária para o mesmo estado populacional e de rotas.

---

## 2. O problema real não é o número total de células

A primeira leitura intuitiva do problema de escala seria comparar diretamente:

```text
Baixa Mesopotâmia: 1.080 células
Terra global em 10 arc-min: milhões de posições de grade
```

Essa comparação é útil como limite superior, mas é conceitualmente incorreta como modelo de custo do FK.

A maior parte das células de uma grade global, em muitos períodos históricos, não participa de nenhum processo causal ativo naquele tick.

Uma célula pode estar vazia e desconectada de:

- população;
- assentamentos;
- infraestrutura;
- rotas;
- migração;
- mercados;
- exploração de recursos;
- entidades políticas;
- eventos extremos relevantes;
- fluxos hidrológicos ou produtivos necessários;
- qualquer vizinhança causal capaz de ativá-la no próximo passo.

Se nada pode escrever nessa célula, ler dela ou alcançá-la naquele intervalo, processá-la integralmente é desperdício computacional.

A escala correta do runtime não deve ser:

```text
Custo ~ número total de células declaradas no World Pack
```

mas idealmente:

```text
Custo ~ estado espacial causalmente vivo
      + fronteira causal
      + grafos e entidades ativas
```

Essa distinção é fundamental para a viabilidade global do FK.

---

## 3. Célula declarada, célula ativa e célula de fronteira

O World Pack pode conter uma célula sem que ela precise ser simulada integralmente.

A proposta arquitetural é separar pelo menos três estados espaciais.

### 3.1 ACTIVE

Célula que participa diretamente de algum processo causal relevante.

Exemplos:

- possui população;
- possui assentamento;
- contém infraestrutura ativa;
- participa de rota;
- contém recurso explorado;
- recebe ou envia fluxo;
- possui evento extremo ativo;
- contém entidade política, militar ou econômica relevante;
- é origem ou destino real de migração;
- possui estado produtivo utilizado pelo sistema.

Essa célula entra nas fases que realmente a consomem.

### 3.2 FRONTIER

Célula ainda não plenamente ativa, mas que pode ser ativada a partir do estado atual.

Exemplos:

- vizinha imediata de célula ocupada;
- destino potencial de migração;
- extensão possível de assentamento;
- célula alcançável por rota em expansão;
- área habitável adjacente;
- local com recurso ou oportunidade detectável;
- célula que pode receber propagação causal no próximo tick.

A FRONTIER não precisa executar todas as fases da mesma forma que uma ACTIVE.

Ela pode ter um kernel muito mais barato, restrito a perguntas como:

```text
é alcançável?
é habitável?
pode receber migração?
pode receber rota?
pode ser ocupada?
existe oportunidade suficiente para ativação?
```

### 3.3 DORMANT

Célula sem participação causal presente e sem possibilidade imediata de ativação.

Idealmente:

```text
DORMANT ≈ custo zero por tick
```

Ela continua existindo no World Pack, preserva seus dados geográficos e pode ser ativada no futuro, mas não participa das fases caras enquanto permanecer causalmente irrelevante.

---

## 4. Ativação dinâmica

A atividade espacial deve ser dinâmica.

Exemplo conceitual:

```text
. . . . .
. F F F .
. F A F .
. F F F .
. . . . .
```

Onde:

```text
A = ACTIVE
F = FRONTIER
. = DORMANT
```

Se uma população migra de `A` para uma célula `F`:

```text
F -> ACTIVE
```

então parte das células DORMANT ao redor dessa nova posição pode tornar-se FRONTIER.

O mapa espacial, portanto, vai sendo despertado pela própria história.

Isso não é um LOD arbitrário e não reduz fidelidade científica. A célula não é simulada com menor qualidade: ela simplesmente não executa processos para os quais não existe causa ou consumidor naquele momento.

---

## 5. Active sets por subsistema

Uma única classificação ACTIVE/FRONTIER/DORMANT ainda pode ser insuficiente.

Mesmo entre células ativas, nem todos os subsistemas precisam percorrer o mesmo conjunto.

O desenho de alto desempenho deve evoluir para conjuntos separados, por exemplo:

```text
climate_active_cells
hydrology_active_cells
agriculture_active_cells
population_active_cells
migration_active_cells
trade_active_cells
settlement_active_cells
disease_active_cells
political_active_cells
```

Uma célula pode precisar de hidrologia e agricultura, mas não de política ou mercado.

O objetivo deve ser evitar a arquitetura:

```text
for every active cell:
    run every FK subsystem
```

E migrar para:

```text
for cell in hydrology_active:
    run hydrology

for cell in agriculture_active:
    run agriculture

for settlement in settlements:
    run settlement systems

for polity in polities:
    run political systems
```

A célula deve ser suporte espacial, não o loop universal de todos os sistemas do FK.

---

## 6. Reinterpretação do benchmark atual

O World Pack atual possui `1.080` células declaradas.

Como ainda não existe um marcador de atividade espacial plenamente implementado, o benchmark recente deve ser lido aproximadamente como:

```text
1.080 células processadas
~28 s / 100 anos
```

Isso dá uma ordem de grandeza bruta de:

```text
28 / 100 / 1080
≈ 0,00026 s por cell-year
≈ 260 µs por cell-year
```

Esse valor não é uma constante física do motor. Ele mistura:

- custo espacial;
- custos fixos;
- relações;
- grupos;
- assentamentos;
- buffers;
- controle de fases;
- verificações;
- estruturas de dados ainda não otimizadas para escala global.

Ainda assim, é útil como referência inicial.

Se o fixture atual tiver algo próximo de 300 células causalmente relevantes entre núcleo e fronteira, um active-set correto já poderia eliminar grande quantidade de trabalho desnecessário.

O ganho máximo puramente espacial, em uma extrapolação ingênua, seria próximo de:

```text
1080 / 300 ≈ 3,6x
```

Na prática o ganho será menor porque parte do custo é fixo e parte não depende de célula, mas esse teste deve ser feito antes de qualquer decisão de reduzir a ambição espacial ou temporal do FK.

---

## 7. Escala local, regional e global

### 7.1 Local

Uma escala local contém poucas centenas ou poucos milhares de células ativas.

É adequada para:

- debugging;
- testes unitários causais;
- teste de um subsistema;
- validação de conservação;
- desenvolvimento de fórmulas;
- investigação de um assentamento ou vale específico.

Essa escala deve ser muito rápida e servir como laboratório do motor.

### 7.2 Regional

Uma escala regional contém milhares ou dezenas de milhares de células ativas, dependendo do recorte e do período.

Exemplos conceituais:

- Baixa Mesopotâmia;
- Crescente Fértil;
- Vale do Nilo;
- Egeu;
- Anatólia;
- planalto iraniano;
- Mediterrâneo central;
- Indo;
- Norte da China.

Ela é extremamente útil para:

- calibração temática;
- desenvolvimento de sentinelas históricas;
- comparação com dados arqueológicos;
- diagnóstico de mecanismos;
- execução de Monte Carlo a custo controlado.

Mesmo que o FK permaneça global como objetivo final, a escala regional continuará sendo indispensável como ferramenta científica.

### 7.3 Global

A escala global é o objetivo mais ambicioso.

Ela preserva a possibilidade de que:

- migrações inter-regionais emerjam;
- doenças atravessem grandes redes;
- tecnologia se difunda entre regiões;
- comércio conecte sistemas antes separados;
- impérios e coalizões atravessem múltiplos núcleos;
- choques ambientais distantes produzam efeitos indiretos;
- história global emerja de um único universo causal.

O problema não é simplesmente ter milhões de células definidas.

A pergunta relevante é:

```text
quantas células estão ACTIVE + FRONTIER em cada período?
```

Como hipótese de engenharia para discussão, foi adotado temporariamente um cenário de aproximadamente `150.000` células causalmente ativas em um período tardio como 1350 d.C.

Esse número não é um dado histórico medido. É uma hipótese de stress test usada para dimensionar a arquitetura.

---

## 8. Extrapolação de 150 mil células

Tomando o benchmark atual apenas como referência linear grosseira:

```text
150.000 / 1.080 ≈ 138,9x
```

Se o custo atual escalasse linearmente sem nenhuma otimização:

```text
~28 s / 100 anos
x 138,9
≈ 3.900 s / 100 anos
≈ 65 min / século
```

Uma trajetória de aproximadamente 5.350 anos poderia chegar a dezenas de horas.

Essa extrapolação não deve ser tratada como previsão de produção, porque o motor ainda não incorpora várias otimizações estruturais essenciais.

Ela serve para mostrar apenas que:

> um Earth Pack global não pode ser construído supondo que o hot path atual permaneça inalterado.

---

## 9. As três opções estratégicas discutidas

### Opção 1 — FK como simulador regional

O FK manteria alta resolução causal e longos horizontes, mas cada sessão executaria apenas uma região.

Vantagens:

- custo controlável;
- calibração muito mais barata;
- diagnóstico científico mais simples;
- paralelização natural entre regiões.

Desvantagens:

- necessidade de fronteiras externas;
- perda de parte da emergência global direta;
- interações distantes precisariam ser agregadas ou sincronizadas entre regiões.

### Opção 2 — FK global com janela temporal reduzida

O motor preservaria o planeta inteiro, mas cada cenário teria horizonte menor.

Exemplos:

```text
4000-3000 a.C.
500 a.C.-500 d.C.
1000-1650 d.C.
```

Vantagens:

- reduz diretamente o número de ticks;
- preserva interações globais.

Desvantagens:

- sacrifica uma das características mais interessantes do projeto: observar emergência e transformação por milênios;
- redução temporal de 5x não resolve necessariamente pressão espacial de 100x ou mais;
- cria uma mudança conceitual maior no produto.

Essa opção parece mais adequada como modo específico de cenário do que como definição principal do FK.

### Opção 3 — Preservar escala global e horizonte longo através de otimização

Essa é a prioridade antes de reduzir a ambição do projeto.

As linhas discutidas incluem:

- active cells;
- frontier barata;
- active sets por subsistema;
- SoA e buffers contíguos;
- índices densos;
- grafos esparsos;
- eliminação de buscas lineares;
- limitação de destination search;
- kernels nativos;
- SIMD;
- multithreading determinístico;
- paralelismo de regiões/componentes desconectados;
- biblioteca de compute em GPU;
- event-driven e dirty propagation onde houver prova de segurança;
- certified macro-steps no futuro.

A decisão recomendada é tentar primeiro a Opção 3. Se ela falhar nos gates de performance, a Opção 1 é preferível à redução do horizonte temporal.

---

## 10. Paralelismo por regiões ou componentes desconectados

Se duas partes do mundo não trocam qualquer estado causal durante determinada fase ou tick, elas não precisam ser executadas sequencialmente.

Exemplo:

```text
Componente A      Componente B      Componente C
    |                  |                  |
 thread 1           thread 2           thread 3
    |                  |                  |
    +------------------+------------------+
                       |
                    barrier
```

O FK já possui uma vantagem importante para isso: determinismo baseado em seed e draws causalmente endereçados não precisa depender da ordem de scheduling dos threads.

O requisito é preservar:

- escrita isolada por worker ou fase;
- reduções em ordem determinística;
- ownership explícito dos buffers;
- barreiras apenas nas dependências reais.

No mundo antigo, regiões causalmente desconectadas podem fornecer grande paralelismo.

No período tardio, comércio, migração, estados e rotas aumentam conectividade, mas isso não elimina necessariamente o paralelismo por fase ou por componente.

---

## 11. Biblioteca de cálculo em GPU

Uma possibilidade futura é criar uma biblioteca de compute da própria Fluxa-lang, genérica e separada do FK.

Ela não deve ser uma biblioteca específica do jogo ou uma biblioteca de vídeo.

A ideia seria algo conceitualmente semelhante a:

```text
std.compute
```

com backends possíveis:

```text
CPU scalar
CPU SIMD
CPU threaded
CUDA
OpenCL
Vulkan Compute
Metal
```

Sistemas adequados para GPU incluem operações regulares sobre arrays:

- clima;
- hidrologia;
- produtividade agrícola;
- exposição;
- dano e recuperação;
- difusão simples;
- transforms vetoriais;
- parte de suitability e capacidade.

Sistemas menos adequados incluem:

- criação dinâmica de assentamentos;
- fissão política;
- topologia de grafos altamente dinâmica;
- diplomacia esparsa;
- buscas de migração complexas;
- lógica fortemente branchy.

O objetivo não é colocar o FK inteiro na GPU.

O desenho provável é híbrido:

```text
FK tick
 |
 +-- numeric field systems -> SIMD / GPU
 |
 +-- entity/graph systems  -> CPU / threads
 |
 +-- deterministic barrier
```

Antes de GPU, kernels nativos e SIMD em CPU devem ser avaliados, porque reduzem complexidade, mantêm portabilidade e podem produzir ganhos substanciais.

---

## 12. Fast-forward matemático: o que foi provado e o que não foi

O FK possui transição causal anual conceitualmente descrita por:

```text
X_(t+1) = F_t(X_t, U_t)
```

Uma trajetória de `N` anos é:

```text
X_(t+N) = F_(t+N-1) o ... o F_t(X_t)
```

O estudo de viabilidade de fast-forward concluiu que o FK atual não possui prova de uma representação compacta geral capaz de substituir essas `N` transições por uma operação sublinear mantendo igualdade exata de todo o estado causal.

Os motivos incluem:

- RNG endereçado por tick;
- thresholds;
- clamps;
- min/max;
- stochastic rounding;
- mudanças de rota;
- migração;
- descobertas e perdas;
- formação de assentamentos;
- mudanças de topologia;
- dependências endógenas entre sistemas.

Portanto, não é válido afirmar que:

```text
forecast(100)
```

é matematicamente equivalente a uma operação compacta `F^100` que evita os 100 estados intermediários.

O forecast atual pode ser exatamente igual ao tickwise porque internamente ainda executa as transições necessárias.

Isso prova determinismo e composicionalidade da trajetória, não compressibilidade temporal geral.

---

## 13. Checkpoints são diferentes de fast-forward

Essa distinção é central.

Para validação e calibração, não é necessário substituir 100 ticks por uma única transformação matemática.

É suficiente executar a trajetória causal uma única vez e observar estados em intervalos definidos.

Exemplo:

```text
0 --------------------------------------------> 5000 anos
   ^    ^    ^    ^                     ^
  100  200  300  400                  5000
```

O motor continua executando:

```text
1, 2, 3, ..., 5000
```

mas a infraestrutura de calibração pode materializar apenas:

```text
100, 200, 300, ..., 5000
```

Essa estratégia preserva exatidão total da trajetória e evita repetir o mesmo prefixo temporal dezenas de vezes.

---

## 14. Shared-prefix trajectory index

Se cada checkpoint fosse executado como forecast independente:

```text
100
200
300
...
5000
```

seriam repetidos os mesmos anos iniciais várias vezes.

A quantidade total de transições seria:

```text
100 + 200 + 300 + ... + 5000
```

Para checkpoints de 100 em 100 anos até 5000:

```text
100 * (1 + 2 + ... + 50)
= 100 * 1275
= 127.500 anos simulados
```

Com trajetória compartilhada:

```text
0 -> 5000
```

executamos apenas:

```text
5.000 anos simulados
```

O ganho teórico em contagem de transições é:

```text
127.500 / 5.000 = 25,5x
```

Esse ganho não vem de aproximação.

Ele vem de eliminar trabalho duplicado.

---

## 15. Impacto prático da estratégia de checkpoints

Se um programa de calibração ingênuo baseado em forecasts independentes levasse:

```text
2 dias
```

um ganho ideal de `25,5x` reduziria a ordem de grandeza para aproximadamente:

```text
1 hora e 53 minutos
```

Se levasse:

```text
27 dias
```

passaria para aproximadamente:

```text
25 horas e 25 minutos
```

Isso acontece sem acelerar um único tick.

Apenas substituindo:

```text
50 trajetórias parcialmente repetidas
```

por:

```text
1 trajetória completa + 50 checkpoints
```

Essa é uma das otimizações mais importantes já identificadas para o programa de calibração do FK.

---

## 16. Checkpoints como estratégia de validação

Para grande parte da calibração estrutural do FK, uma cadência de 100 anos é suficiente como baseline de observação.

Exemplos de variáveis que podem ser avaliadas em checkpoints centenários:

- população regional;
- distribuição populacional;
- urbanização;
- quantidade e tamanho de assentamentos;
- área cultivada;
- produtividade agregada;
- provisionamento;
- conectividade;
- comércio;
- estrutura institucional;
- escala de entidades políticas;
- métricas de mobilidade;
- capacidade material;
- agregados de conhecimento.

A proposta não é afirmar que toda evidência histórica possui resolução de 100 anos.

O desenho correto é:

```text
baseline calibration cadence = 100 years
```

com observações adicionais quando o dado histórico justificar maior resolução.

---

## 17. Eventos e sentinelas com resolução própria

Sentinelas históricas não precisam ser limitadas à grade de 100 anos.

Exemplo:

```text
macro calibration:
100-year checkpoints

sentinel window:
janela histórica específica

event analysis:
resolução anual ou multi-anual conforme necessário
```

Um evento como um colapso, invasão, epidemia ou formação política pode precisar de uma janela temporal mais precisa.

O checkpoint centenário serve para reduzir custo de observação e função objetiva, não para apagar informação causal do runtime.

---

## 18. Checkpoint não precisa copiar o estado inteiro

A execução causal precisa manter o estado completo `X_t`.

A infraestrutura de calibração, porém, pode armazenar apenas projeções necessárias.

Um checkpoint pode conter, por exemplo:

```text
population aggregates
settlement distribution
urban fraction
food/security indicators
trade connectivity
political aggregates
sentinel observer state
selected checksums
```

Isso evita copiar buffers gigantes a cada 100 anos.

O checkpoint deve ser entendido como um snapshot de observação para calibração, e não necessariamente como um save completo do runtime.

Quando for necessário replay ou branching, um checkpoint causal completo pode existir como mecanismo separado.

---

## 19. Paralelização da calibração

Depois de eliminar forecasts redundantes, a unidade natural do programa empírico passa a ser a trajetória.

Exemplo:

```text
Seed 001 / K-set A -> worker 1
Seed 002 / K-set A -> worker 2
Seed 003 / K-set A -> worker 3
Seed 004 / K-set A -> worker 4
```

Cada trajetória produz todos os checkpoints necessários.

Assim, o problema da calibração deixa de ser:

```text
muitos horizontes x muitas seeds x muitos K
```

como execuções independentes.

Passa a ser:

```text
muitas trajetórias independentes
```

Essa estrutura é muito mais amigável a:

- múltiplos cores;
- múltiplos processos;
- várias máquinas;
- filas de jobs;
- clusters;
- eventualmente GPU para kernels internos.

---

## 20. Relação entre otimizações

O ganho de shared-prefix é ortogonal a várias otimizações de runtime.

Em princípio, podemos combinar:

```text
shared-prefix checkpoints
x active cells
x active sets por subsistema
x SoA/cache locality
x SIMD/native kernels
x threading determinístico
x melhores algoritmos de grafo
x GPU onde apropriado
```

Esses fatores não devem ser multiplicados ingenuamente porque existem limites de Amdahl, memória, sincronização e sobreposição entre ganhos.

Mas a conclusão arquitetural permanece:

> o benchmark atual está muito distante de representar o limite de desempenho possível do FK.

O motor atual ainda funciona principalmente como reference causal engine, não como high-throughput global simulation engine.

---

## 21. Ordem recomendada de trabalho

Antes de decidir que o FK precisa ser regional ou temporalmente limitado, a ordem recomendada é:

### Etapa 1 — Active-cell execution

Implementar:

- marcador ACTIVE;
- marcador FRONTIER;
- DORMANT fora do hot path;
- ativação/desativação determinística;
- testes de equivalência contra referência full-grid.

### Etapa 2 — Profiling por fase

Registrar por tick:

```text
phase
wall time
active cells
active edges
active groups
settlements
polities
relations
```

Derivar métricas como:

```text
ns / active-cell / phase
ns / edge
ns / settlement
ns / group
```

### Etapa 3 — Active sets por subsistema

Evitar que todo sistema percorra todas as células espacialmente ativas.

### Etapa 4 — SoA e kernels nativos

Mover hot paths numéricos para buffers contíguos e loops vetorizáveis.

### Etapa 5 — Multithreading determinístico

Paralelizar componentes ou chunks independentes com barreiras explícitas.

### Etapa 6 — Compute/GPU experimental

Testar offload apenas nos subsistemas adequados.

### Etapa 7 — Fast-forward certificado

Somente depois, investigar macro-steps matematicamente prováveis em subsistemas específicos.

Não usar o fato de checkpoints baterem como prova de fast-forward geral.

---

## 22. Benchmarks de escala recomendados

Antes de construir o Earth Pack completo, criar fixtures sintéticos que permitam medir:

```text
30k active cells
100k active cells
150k active cells
250k active cells
```

Com diferentes densidades:

```text
sparse
medium
dense
```

Cada benchmark deve variar também:

- arestas de mobilidade;
- rotas;
- grupos;
- assentamentos;
- mercados;
- relações;
- entidades políticas;
- distribuição espacial.

O objetivo não é perguntar apenas:

```text
quantas células o FK suporta?
```

mas:

```text
qual é o custo por tipo de estado causal ativo?
```

---

## 23. Gate de viabilidade

Uma decisão entre simulador global, regional ou temporalmente reduzido deve ser baseada em benchmark, não em extrapolação isolada.

O gate deve usar pelo menos:

```text
150.000 active/frontier cells
horizonte longo
estado social progressivamente denso
```

E medir:

- wall time;
- memória;
- custo por fase;
- escalabilidade por core;
- escalabilidade por densidade de grafo;
- determinismo;
- igualdade com backend de referência;
- eficiência de checkpoints;
- custo de múltiplas seeds.

Somente depois desse gate deve ser tomada uma decisão definitiva.

---

## 24. Decisão provisória

A prioridade atual deve ser:

```text
1. preservar FK global + horizonte longo
2. tentar resolver por arquitetura e otimização
3. se necessário, reduzir simultaneidade espacial por regionalização
4. usar janelas temporais curtas como modo adicional, não como definição principal
```

O motivo é conceitual.

A característica central do FK é observar estruturas simples se transformando ao longo de milhares de anos.

Reduzir o horizonte temporal remove parte importante dessa proposta.

Regionalização preserva o tempo, mas perde parte da emergência global.

Otimização é a única alternativa que preserva ambos.

Portanto, ela deve ser esgotada antes de redefinir o escopo do motor.

---

## 25. Conclusão

Três conclusões principais emergem desta análise.

### 25.1 Célula vazia não deve custar como célula causalmente viva

O World Pack pode ser global sem que o runtime processe todas as suas células a cada ano.

O custo deve seguir:

```text
ACTIVE + FRONTIER + entidades/grafos relevantes
```

não o tamanho físico total do dataset.

A introdução de activity markers e active sets é, portanto, uma mudança arquitetural de primeira ordem, não uma micro-otimização.

### 25.2 A escala regional continua essencial, mesmo se o FK for global

Regiões são necessárias para:

- desenvolvimento;
- calibração;
- diagnóstico;
- testes históricos;
- sentinelas;
- Monte Carlo;
- profiling.

Mas elas não precisam necessariamente substituir o World Pack global como objetivo final.

### 25.3 Checkpoints tornam a calibração muito mais viável

A impossibilidade atual de provar um fast-forward temporal geral não impede uma calibração eficiente.

Uma única trajetória causal pode produzir checkpoints de 100 em 100 anos.

Para `100, 200, ..., 5000`, isso reduz a contagem de transições de `127.500` para `5.000`, um ganho teórico de `25,5x` em relação a forecasts independentes.

O checkpoint é uma estratégia de observação e validação, não um atalho causal.

Essa distinção permite preservar simultaneamente:

- exatidão;
- determinismo;
- replay;
- causalidade;
- eficiência empírica.

O maior gargalo restante passa a ser tornar **uma trajetória global longa** suficientemente barata.

Esse é o problema de engenharia que deve orientar a próxima fase de performance do Fluxa Kismet.
