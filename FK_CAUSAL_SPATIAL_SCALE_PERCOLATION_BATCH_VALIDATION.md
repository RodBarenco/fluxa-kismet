# Escala Espacial Causal, Percolação e Validação Estatística por Batches

- **Data:** 2026-08-10
- **Projeto:** Fluxa Kismet (FK)
- **Escopo:** fundamentação matemática da atividade espacial, escala de simulação, checkpoints, calibração e validação histórica por Sentinels
- **Status:** diretriz conceitual para validação e futura otimização do motor

---

## 1. Objetivo

Fluxa Kismet foi concebido para produzir trajetórias históricas emergentes a partir de mecanismos causais, e não para reproduzir uma cronologia previamente programada.

Esse princípio cria dois problemas ligados entre si:

1. **escala espacial** — uma futura simulação da Terra pode conter um número muito grande de células;
2. **escala estatística** — uma única trajetória não é evidência suficiente para calibrar o modelo ou validar fenômenos históricos emergentes.

A solução conceitual proposta neste documento é separar três coisas:

```text
espaço declarado
≠
espaço causalmente ativo
≠
espaço observado para validação
```

O World Pack pode conter uma quantidade muito grande de células.

Entretanto, apenas uma fração delas precisa participar das transições causais em determinado instante.

Da mesma forma, uma trajetória pode conter milhares de ticks anuais, mas a calibração não precisa necessariamente comparar todos eles individualmente.

Finalmente, a validação histórica não deve depender de uma única trajetória, mas da distribuição de resultados produzida por um **batch de simulações**.

A combinação desses princípios permite preservar a ambição original do FK:

> **simular história como processo causal contínuo, mas medir sua plausibilidade estatisticamente e calcular somente aquilo que naquele momento pertence ao sistema causal ativo.**

---

## 2. Estado espacial do FK

Considere o conjunto total de células declarado por um World Pack:

\[
V = \{v_1,v_2,\dots,v_n\}
\]

Esse conjunto representa o espaço potencial da simulação.

A existência de uma célula em \(V\), entretanto, não implica que ela precise participar do cálculo completo em todo tick.

Definimos três estados espaciais conceituais.

### 2.1. ACTIVE

Uma célula é `ACTIVE` quando contém ou participa diretamente de algum estado causal relevante.

Exemplos possíveis:

- população;
- assentamento;
- produção;
- infraestrutura;
- rota utilizada;
- recurso explorado;
- estoque material;
- entidade ou processo espacial;
- evento em curso;
- outra variável que tenha consequência causal no próximo estado.

Se \(A_t\) representa o conjunto de células ativas no instante \(t\):

\[
A_t \subseteq V
\]

### 2.2. FRONTIER

Uma célula é `FRONTIER` quando ainda não pertence plenamente ao estado ativo, mas pode ser alcançada por algum processo originado no conjunto ativo.

Chamaremos esse conjunto de:

\[
F_t
\]

Uma célula de fronteira pode tornar-se ativa, por exemplo, por:

- migração;
- expansão de assentamento;
- abertura de rota;
- exploração de recursos;
- ocupação;
- difusão;
- expansão de infraestrutura;
- outro mecanismo causal espacialmente transmissível.

Assim:

\[
F_t \subseteq V \setminus A_t
\]

### 2.3. DORMANT

As demais células pertencem ao conjunto:

\[
D_t = V \setminus (A_t \cup F_t)
\]

Essas células existem no mundo, possuem propriedades geográficas e podem tornar-se relevantes futuramente, mas naquele instante não possuem caminho causal imediato que justifique sua participação em todas as fases da transição.

Portanto:

\[
V = A_t \cup F_t \cup D_t
\]

com os conjuntos mutuamente exclusivos.

---

## 3. Princípio fundamental de escala

Uma implementação espacial ingênua possui custo aproximadamente relacionado ao tamanho total do mundo:

\[
C_t \propto |V|
\]

Isso significa que cada tick percorre todas as células independentemente de elas participarem ou não da dinâmica corrente.

Essa abordagem é inadequada para um simulador histórico global.

O objetivo do FK deve ser aproximar o custo espacial de:

\[
C_t \propto |A_t| + |F_t| + |E_t|
\]

onde:

- \(A_t\) = células causalmente ativas;
- \(F_t\) = fronteira causal;
- \(E_t\) = relações ou arestas espaciais relevantes naquele estado.

O tamanho completo do World Pack deixa então de ser a principal variável de custo.

O que importa passa a ser o **estado vivo da simulação**.

Em outras palavras:

> uma célula que existe geograficamente, mas que não participa de nenhum processo causal presente nem pode ser imediatamente alcançada por um processo ativo, não deve ter o mesmo custo de uma célula populada, conectada e economicamente ativa.

---

## 4. Benchmark atual e importância dessa distinção

O atual World Pack de engenharia da Baixa Mesopotâmia contém:

\[
36 \times 30 = 1080
\]

células.

Esse pack foi criado como fixture sintético de engenharia e não como reconstrução histórica definitiva da Mesopotâmia.

Os benchmarks atuais, portanto, precisam ser interpretados com cuidado.

Na implementação que originou os resultados existentes, ainda não havia uma distinção operacional completa entre células causalmente ativas e células espacialmente presentes.

Assim, uma parte relevante do custo observado representa cálculo efetuado sobre células que, conceitualmente, poderiam estar fora do conjunto causal ativo.

Isso significa que o benchmark atual mede aproximadamente:

\[
C_{\text{current}}(1080)
\]

e não:

\[
C_{\text{ideal}}(|A_t|+|F_t|)
\]

Essa diferença é crucial ao extrapolar resultados regionais para uma futura Terra global.

Não é matematicamente correto assumir que:

\[
\frac{C_{\text{Earth}}}{C_{\text{Mesopotamia}}}
=
\frac{|V_{\text{Earth}}|}{1080}
\]

se o motor futuro não percorrer todas as células globais.

A variável relevante passa a ser:

\[
\frac{|A_t^{Earth}|+|F_t^{Earth}|}
{|A_t^{Regional}|+|F_t^{Regional}|}
\]

e não a proporção entre os tamanhos das grades completas.

---

## 5. Introdução do conceito de percolação

A evolução espacial de `DORMANT → FRONTIER → ACTIVE` possui uma analogia útil com processos de **percolação em grafos**.

Essa analogia deve ser utilizada com precisão.

O FK não deve, neste estágio, afirmar que sua dinâmica histórica é matematicamente equivalente a um modelo clássico de *invasion percolation*.

A dinâmica do FK é mais rica: a ativação espacial pode depender de população, recursos, custo, instituições, conhecimento, infraestrutura, eventos e outras variáveis endógenas.

Entretanto, a **estrutura de propagação da atividade** pode ser representada de maneira semelhante a uma percolação dinâmica.

Considere um grafo:

\[
G_t = (V,E_t)
\]

onde:

- \(V\) são as células existentes;
- \(E_t\) representa relações de alcançabilidade causal no instante \(t\).

Essas relações podem representar:

- vizinhança espacial;
- mobilidade;
- rotas;
- conectividade hidrológica;
- outras relações espacialmente relevantes.

Uma célula dormente \(j\) pode entrar na fronteira se existir alguma célula ativa \(i\) tal que:

\[
(i,j) \in E_t
\]

e as condições de ativação sejam satisfeitas.

De forma abstrata:

\[
j \in F_{t+1}
\quad\text{se}\quad
\exists i \in A_t :
(i,j)\in E_t
\land
\Phi(i,j,X_t)=1
\]

onde \(\Phi\) representa o conjunto de condições causais exigidas pelo modelo.

A passagem de fronteira para ativa pode ser representada por:

\[
j \in A_{t+1}
\quad\text{se}\quad
j\in F_t
\land
\Psi(j,X_t)=1
\]

onde \(\Psi\) representa um evento causal efetivo de ocupação ou utilização.

Assim, o domínio espacial ativo não precisa ser conhecido antecipadamente.

Ele **emerge junto com a própria história simulada**.

---

## 6. Por que a analogia com percolação é importante

Essa representação produz uma consequência conceitual importante.

O FK não precisa decidir previamente:

> “essas são as regiões historicamente importantes.”

Isso introduziria conhecimento retrospectivo no motor.

Em vez disso:

```text
estado inicial
      ↓
processos causais
      ↓
expansão das fronteiras
      ↓
novas células tornam-se ativas
      ↓
novas conexões surgem
      ↓
o domínio causal cresce
```

Uma região torna-se relevante porque algum processo do modelo chegou até ela.

Não porque o motor sabe antecipadamente que ela será historicamente importante.

Isso mantém a filosofia fundamental do FK:

> **história é resultado da simulação, não entrada oculta do simulador.**

---

## 7. Percolação e escala local, regional e global

A mesma formulação permite utilizar o FK em diferentes escalas sem alterar sua lógica fundamental.

### 7.1. Escala local

Um domínio pequeno pode possuir:

\[
|V| \approx 10^3
\]

células.

É o caso aproximado do atual fixture da Baixa Mesopotâmia.

Nesse contexto, mesmo uma varredura integral ainda pode parecer aceitável.

Entretanto, ela mascara problemas que se tornam críticos quando \(V\) cresce.

### 7.2. Escala regional

Um domínio regional maior pode atingir:

\[
|V| \approx 10^4
\text{ ou }
10^5
\]

células.

Nesse estágio, a diferença entre:

\[
|V|
\]

e:

\[
|A_t| + |F_t|
\]

passa a dominar a viabilidade computacional.

### 7.3. Escala global

Uma Terra completa em alta resolução pode possuir milhões de células declaradas.

Entretanto, isso não significa que milhões de células devam estar simultaneamente no conjunto causal ativo.

A hipótese relevante passa a ser:

\[
|A_t| + |F_t| \ll |V|
\]

sobretudo em períodos históricos mais antigos.

Para análise de viabilidade, pode-se utilizar um cenário de estresse hipotético como:

\[
|A_t|+|F_t|\approx150\,000
\]

células em períodos tardios.

Esse número não deve ser tratado como estimativa histórica calibrada.

É apenas uma hipótese operacional útil para avaliar a ordem de grandeza que uma futura simulação global pode precisar sustentar.

---

## 8. A dimensão temporal permanece causalmente sequencial

Seja \(X_t\) o estado causal completo do FK e:

\[
X_{t+1}=F_t(X_t,U_t)
\]

a transição anual.

Uma trajetória de \(N\) anos é:

\[
X_{t+N}
=
F_{t+N-1}
\circ\dots\circ
F_t(X_t)
\]

No modelo completo atual, não foi demonstrada uma representação compacta capaz de substituir genericamente essas \(N\) transições por um salto sublinear exato.

Isso ocorre porque estados intermediários podem alterar:

- thresholds;
- clamps;
- migração;
- descoberta;
- assentamentos;
- relações;
- topologia;
- eventos;
- resultados estocásticos indexados por tick.

Portanto:

> o FK não deve confundir execução de vários ticks em uma única chamada com fast-forward matemático.

---

## 9. Checkpoints não são fast-forward

Essa distinção é essencial para o programa de validação.

Suponha que desejemos observar:

\[
100,\ 200,\ 300,\dots,5000
\]

anos.

Uma estratégia ingênua seria executar trajetórias independentes:

\[
100+200+300+\dots+5000
\]

Como existem 50 checkpoints:

\[
\sum_{k=1}^{50}100k
=
100\frac{50\cdot51}{2}
=
127\,500
\]

anos causais executados.

Entretanto, todos esses horizontes compartilham o mesmo prefixo.

Logo, basta executar:

\[
5000
\]

ticks uma única vez e observar o estado nos anos desejados.

O ganho ideal em quantidade de transições é:

\[
S=
\frac{127\,500}{5000}
=
25.5
\]

Ou seja:

> **checkpoints de prefixo compartilhado reduzem em aproximadamente 25,5 vezes o trabalho de uma validação com horizontes independentes de 100 a 5000 anos.**

Essa estratégia não elimina ticks.

Ela elimina **repetição de ticks já calculados**.

---

## 10. Checkpoints como unidade de calibração

Uma trajetória pode ser executada normalmente:

```text
t0
↓
tick
↓
tick
↓
...
↓
t5000
```

enquanto a função de calibração observa apenas:

```text
100
200
300
...
5000
```

Assim, para cada conjunto de parâmetros e seed:

\[
\text{custo causal}
=
5000\text{ ticks}
\]

enquanto o número de observações pode ser:

\[
50
\]

sem exigir 50 trajetórias independentes.

A função objetivo pode assumir uma forma geral como:

\[
L(\theta)
=
\sum_{c\in C}
w_c
D\left(
O_c^{sim}(\theta),
O_c^{ref}
\right)
\]

onde:

- \(\theta\) representa os parâmetros calibráveis;
- \(C\) é o conjunto de checkpoints;
- \(O_c^{sim}\) são observações simuladas no checkpoint;
- \(O_c^{ref}\) são observações de referência;
- \(D\) é uma métrica de distância ou perda;
- \(w_c\) representa o peso daquele checkpoint.

---

## 11. Checkpoints não precisam possuir resolução uniforme

Cem anos deve ser tratado como **cadência basal de observação**, não como uma limitação epistemológica do FK.

Alguns fenômenos possuem dados históricos ou arqueológicos com resolução mais ampla.

Outros possuem janelas temporais muito mais específicas.

Portanto, o conjunto de checkpoints pode ser:

\[
C=
C_{regular}
\cup
C_{event}
\]

onde:

\[
C_{regular}
=
\{100,200,300,\dots\}
\]

e:

\[
C_{event}
=
\{\text{janelas específicas relevantes}\}
\]

Assim:

- tendências demográficas podem ser avaliadas em intervalos centenários;
- urbanização pode ser comparada em janelas arqueológicas;
- colapsos podem usar intervalos mais estreitos;
- eventos políticos reconhecidos podem receber resolução temporal própria.

---

## 12. Por que uma trajetória individual não valida o FK

O FK possui componentes estocásticos e pretende produzir história emergente.

Consequentemente, uma única execução:

\[
X^{(1)}
\]

não representa o comportamento do modelo.

Ela representa apenas uma amostra.

O objeto científico relevante é a distribuição:

\[
X \sim P_\theta(X)
\]

produzida pelo modelo sob parâmetros \(\theta\).

Portanto, calibração e validação devem utilizar múltiplas seeds.

Se executamos:

\[
N
\]

trajetórias:

\[
X^{(1)},X^{(2)},\dots,X^{(N)}
\]

podemos estimar propriedades da distribuição gerada pelo FK.

---

## 13. Batch como unidade natural de validação

Chamaremos de **batch** o conjunto de trajetórias independentes executadas sob a mesma versão do motor, World Pack e conjunto de parâmetros, variando principalmente a seed causal.

Formalmente:

\[
B(\theta)
=
\{
X^{(1)}(\theta),
X^{(2)}(\theta),
\dots,
X^{(N)}(\theta)
\}
\]

O batch é a unidade correta para responder perguntas como:

- qual distribuição populacional emerge?
- qual frequência de urbanização ocorre?
- quando assentamentos relevantes tendem a surgir?
- qual a variância temporal de determinado processo?
- determinada estrutura aparece de forma robusta ou apenas excepcional?
- o modelo apresenta colapsos excessivamente frequentes?
- uma região quase nunca organiza estruturas que historicamente eram plausíveis?

---

## 14. Sentinels devem ser avaliados em batches

O Historical Recognition Engine do FK deve permanecer uma camada observadora: ele reconhece configurações produzidas pela simulação, mas não altera sua causalidade.

Isso é especialmente importante para os Historical Sentinels.

Um Sentinel não deve responder simplesmente:

```text
Uruk apareceu?
sim/não
```

em uma única trajetória.

Ele deve produzir uma classificação para cada run.

Por exemplo:

\[
S_i
\in
\{
STRONG,
PARTIAL,
NO\_MATCH
\}
\]

e uma classificação temporal:

\[
T_i
\in
\{
TOO\_EARLY,
PLAUSIBLE,
TOO\_LATE
\}
\]

A validação ocorre então sobre a distribuição dessas classificações no batch.

---

## 15. Frequência de reconhecimento

Para um Sentinel \(S\), podemos calcular:

\[
p_{strong}
=
\frac{N_{strong}}{N}
\]

\[
p_{partial}
=
\frac{N_{partial}}{N}
\]

\[
p_{none}
=
\frac{N_{no\_match}}{N}
\]

com:

\[
p_{strong}
+
p_{partial}
+
p_{none}
=
1
\]

Isso produz uma informação muito mais rica que uma única trajetória.

Exemplo hipotético:

```text
Uruk-like

STRONG   = 68%
PARTIAL  = 24%
NO_MATCH = 8%
```

Isso descreve um comportamento recorrente do modelo.

Já:

```text
STRONG = 2%
```

indicaria que o fenômeno é possível, mas extremamente raro sob aquela parametrização.

---

## 16. Distribuição temporal dos Sentinels

Para runs nas quais um Sentinel é reconhecido, registramos também seu instante de ocorrência:

\[
\tau_1,\tau_2,\dots,\tau_m
\]

Podemos calcular:

\[
\bar{\tau}
=
\frac{1}{m}
\sum_{i=1}^m\tau_i
\]

bem como:

- mediana;
- quantis;
- intervalo interquartil;
- desvio;
- frequência dentro da janela plausível.

Mais importante que a média isolada é a distribuição:

\[
P(\tau_S)
\]

O FK pode então responder:

> quando esse tipo de estrutura tende a emergir sob o modelo?

e não:

> em qual ano o motor programou esse evento?

---

## 17. Validação multidimensional dos Sentinels

O reconhecimento histórico não deve ser unidimensional.

Uma ocorrência pode ser avaliada em dimensões como:

\[
R=
(
r_{timing},
r_{geography},
r_{structure},
r_{scale},
\dots
)
\]

Portanto, o batch pode produzir distribuições para cada dimensão.

Exemplo hipotético:

```text
Persia-like

reconhecimento estrutural:  71%
geografia plausível:        66%
timing plausível:           59%
STRONG geral:               48%
```

Isso permite diagnosticar **onde** o modelo diverge.

Talvez ele produza a estrutura correta frequentemente, mas cedo demais.

Ou no período correto, mas com escala geográfica inadequada.

Essa informação é muito mais útil para calibração do que uma resposta binária.

---

## 18. Sentinels negativos

A validação deve incluir também fenômenos que **não deveriam ocorrer frequentemente**.

Seja um Sentinel negativo \(S^-\).

Podemos calcular:

\[
p_{false}
=
\frac{N_{\text{ocorrências indevidas}}}{N}
\]

O objetivo não é apenas maximizar o reconhecimento de estruturas históricas.

É também impedir que o modelo produza indiscriminadamente essas estruturas em condições inadequadas.

Um motor no qual “Rome-like” emerge em quase toda região não está validado apenas porque Roma aparece.

Ele está **superproduzindo determinada classe estrutural**.

Sentinels negativos ajudam a detectar esse problema.

---

## 19. Por que batches são melhores para ajuste dos Sentinels

Os Sentinels possuem thresholds e critérios classificatórios.

Ajustá-los usando uma única trajetória levaria facilmente a overfitting.

Exemplo:

```text
seed 42:
score = 0.73
```

Ajustar o threshold para:

```text
0.72
```

porque essa trajetória “parece correta” não possui força estatística.

Em um batch podemos observar a distribuição:

\[
Z_S
=
\{
z_1,z_2,\dots,z_N
\}
\]

dos scores brutos de reconhecimento.

Então os thresholds podem ser analisados em relação à distribuição global e aos casos conhecidos.

Isso permite identificar:

- separação entre `STRONG` e `PARTIAL`;
- sobreposição excessiva;
- falsos positivos;
- falsos negativos;
- sensibilidade exagerada;
- critérios que não discriminam adequadamente os estados.

Assim:

> **os thresholds dos Sentinels devem ser ajustados sobre distribuições de resultados, não sobre exemplos isolados.**

---

## 20. Separação entre calibração causal e calibração do observador

Essa distinção precisa permanecer absoluta.

Existem duas famílias de parâmetros.

### 20.1. Parâmetros causais

São parâmetros pertencentes às fórmulas do FK.

Representamos por:

\[
\theta
\]

Eles alteram a trajetória:

\[
P_\theta(X)
\]

### 20.2. Parâmetros de reconhecimento

São critérios utilizados pelo observador histórico.

Representamos por:

\[
\phi
\]

Eles alteram somente:

\[
R_\phi(X)
\]

e nunca:

\[
P_\theta(X)
\]

Portanto:

\[
X
\sim
P_\theta
\]

e somente depois:

\[
S
=
R_\phi(X)
\]

O caminho inverso é proibido.

Nunca:

\[
S_{target}
\rightarrow
P_\theta
\]

como mecanismo causal direto.

---

## 21. Pipeline estatístico recomendado

O pipeline conceitual passa a ser:

```text
WORLD PACK
    │
    ▼
parâmetros θ
    │
    ▼
BATCH DE SEEDS
    │
    ├── trajetória 1
    ├── trajetória 2
    ├── trajetória 3
    ├── ...
    └── trajetória N
            │
            ▼
CHECKPOINTS
100, 200, 300, ...
            │
            ▼
OBSERVADORES
            │
            ├── população
            ├── assentamentos
            ├── urbanização
            ├── organização
            └── Sentinels
                    │
                    ▼
DISTRIBUIÇÕES
                    │
                    ▼
VALIDAÇÃO / CALIBRAÇÃO
```

O princípio é:

> **simular continuamente, observar discretamente e avaliar estatisticamente.**

---

## 22. Tamanho dos batches

Diferentes ordens de tamanho devem ser usadas conforme o objetivo experimental.

Como princípio:

```text
N pequeno
→ smoke test

N moderado
→ exploração

N maior
→ regressão estatística

N muito maior
→ calibração e release validation
```

Uma única seed serve para debug.

Algumas dezenas servem para inspeção inicial.

Centenas começam a caracterizar distribuições.

Milhares tornam-se importantes para:

- fenômenos raros;
- tails;
- probabilidades pequenas;
- parâmetros críticos;
- validação de release.

---

## 23. Checkpoints e batches se complementam

Esses dois conceitos resolvem dimensões diferentes do problema.

### Checkpoints

reduzem repetição temporal dentro de cada trajetória.

Em vez de:

\[
100+200+\dots+5000
\]

executamos:

\[
5000
\]

ticks.

### Batches

caracterizam a distribuição estocástica entre trajetórias.

Em vez de confiar em:

\[
X^{(1)}
\]

avaliamos:

\[
X^{(1)},\dots,X^{(N)}
\]

Portanto:

```text
CHECKPOINT
= eficiência temporal da observação

BATCH
= validade estatística da conclusão
```

---

## 24. Unidade científica do FK

O resultado científico elementar do FK não deve ser:

> “na seed 418 a cidade surgiu no ano X.”

A unidade relevante passa a ser algo como:

```text
World Pack
+
versão do engine
+
parâmetros
+
N seeds
+
distribuição de checkpoints
+
distribuição de Sentinels
```

Ou formalmente:

\[
Experiment
=
(W,E,\theta,N,C,R)
\]

onde:

- \(W\) = World Pack;
- \(E\) = versão do engine;
- \(\theta\) = parâmetros causais;
- \(N\) = tamanho do batch;
- \(C\) = checkpoints;
- \(R\) = observadores e Sentinels.

Isso torna um resultado reprodutível e comparável entre versões.

---

## 25. Implicação para o desenvolvimento dos Sentinels

O melhor momento para ajustar definitivamente os Sentinels não é enquanto observamos trajetórias únicas de engenharia.

Primeiro o motor deve produzir batches suficientes para revelar a distribuição natural dos estados emergentes.

Só então podemos avaliar se os critérios de reconhecimento:

- discriminam corretamente estruturas;
- possuem thresholds adequados;
- são excessivamente permissivos;
- são excessivamente restritivos;
- confundem estruturas diferentes;
- possuem timing adequado;
- geram falsos positivos regionais.

Portanto:

> **os batches não são apenas uma ferramenta para testar os Sentinels; eles são a principal evidência necessária para calibrar o próprio sistema de reconhecimento.**

---

## 26. Ordem epistemológica correta

O processo deve respeitar esta ordem:

```text
1. mecanismo causal
      ↓
2. trajetória
      ↓
3. batch de trajetórias
      ↓
4. distribuição de estados
      ↓
5. reconhecimento
      ↓
6. distribuição de Sentinels
      ↓
7. comparação histórica
      ↓
8. calibração
```

Nunca:

```text
evento histórico esperado
      ↓
forçar mecanismo causal
```

nem:

```text
uma trajetória conveniente
      ↓
ajustar Sentinel para reconhecê-la
```

---

## 27. Consequência arquitetural geral

Os três princípios apresentados neste documento são complementares.

### Princípio espacial

\[
C_t
\propto
|A_t|+|F_t|+|E_t|
\]

e não ao tamanho completo do World Pack.

### Princípio temporal

\[
X_{t+N}
\]

continua sendo produzido pela sequência causal de ticks, salvo quando existir prova específica de composição exata.

Checkpoints apenas evitam recalcular prefixos.

### Princípio estatístico

Uma trajetória individual é uma amostra.

O comportamento do modelo é caracterizado por:

\[
B(\theta)
=
\{X^{(1)},\dots,X^{(N)}\}
\]

e os Sentinels devem ser avaliados sobre essa distribuição.

---

## 28. Conclusão

O problema de escala do FK não deve ser tratado apenas como uma questão de velocidade computacional.

Ele possui uma estrutura matemática e epistemológica própria.

Espacialmente, a existência de milhões de células potenciais não implica que milhões de células devam participar de todo tick.

A separação entre:

```text
DORMANT
FRONTIER
ACTIVE
```

permite interpretar a expansão histórica como uma propagação dinâmica sobre um grafo causal, análoga a um processo de percolação, sem transformar essa analogia em uma hipótese física indevidamente forte.

Temporalmente, o FK continua respeitando a sequência causal anual.

A ausência atual de uma prova para fast-forward exato genérico não impede uma grande redução de custo na validação: uma única trajetória pode produzir todos os checkpoints necessários.

Para checkpoints:

```text
100, 200, 300, ..., 5000
```

o prefixo compartilhado reduz:

\[
127\,500
\]

ticks potenciais para:

\[
5000
\]

um ganho teórico de:

\[
25.5\times
\]

naquele padrão de consulta.

Finalmente, a validação histórica precisa abandonar a ideia de que uma trajetória individual possa confirmar ou refutar o modelo.

O objeto relevante é o **batch**.

E é justamente sobre os batches que os Historical Sentinels atingem sua finalidade real.

Eles não existem para verificar se o FK repetiu a história.

Existem para responder perguntas como:

> Com que frequência determinada classe estrutural emerge?

> Em qual distribuição temporal?

> Em quais regiões?

> Com qual intensidade?

> Quantas vezes aparece apenas parcialmente?

> Quantas vezes não aparece?

> Quantas vezes surge quando não deveria?

É essa distribuição de resultados — e não uma seed individual — que deve orientar tanto a validação empírica quanto o ajuste dos critérios dos Sentinels.

Assim, o programa de validação do Fluxa Kismet pode ser resumido em uma frase:

> **calcular somente o espaço causalmente vivo, preservar integralmente a trajetória causal e julgar o modelo pela distribuição de histórias que ele é capaz de produzir.**

---

## 29. Referências bibliográficas para consulta

- GRIMMETT, Geoffrey R. *Percolation*. 2. ed. Berlin: Springer, 1999. DOI: 10.1007/978-3-662-03981-6.
- STAUFFER, Dietrich; AHARONY, Amnon. *Introduction to Percolation Theory*. 2. ed. London: Taylor & Francis, 1994.
- WILKINSON, David; WILLEMSEN, Jorge F. Invasion percolation: a new form of percolation theory. *Journal of Physics A: Mathematical and General*, v. 16, n. 14, p. 3365–3376, 1983. DOI: 10.1088/0305-4470/16/14/028.
- NEWMAN, Mark E. J. *Networks: An Introduction*. Oxford: Oxford University Press, 2010.
- ROBERT, Christian P.; CASELLA, George. *Monte Carlo Statistical Methods*. 2. ed. New York: Springer, 2004.
- NIST/SEMATECH. *e-Handbook of Statistical Methods*. National Institute of Standards and Technology.
- FLUXA KISMET. *Mathematical Fast-Forward Feasibility*. Documento interno do projeto, 2026.
- FLUXA KISMET. *Historical Recognition Engine*. Documento interno do projeto.
- FLUXA KISMET. *FK Historical Sentinel Validation*. Documento interno do projeto.
- FLUXA KISMET. *Headless Simulation Tests*. Documento interno do projeto.
