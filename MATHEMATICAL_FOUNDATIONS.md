# Bases matemáticas, dados e referências

Este documento é o mapa público e auditável da matemática efetivamente usada
pelo Fluxa Kismet. Ele descreve o estado do motor `0.15.0` (M9.2), protocolo
`0.16.0` e fórmula `fk-formulas-m9-surplus-capital/1.0.0`.

O objetivo é permitir que uma pessoa interessada descubra:

- quais equações realmente alteram a simulação;
- quais números são parâmetros de engenharia e quais vêm de dados externos;
- quais artigos sustentam a forma de um modelo;
- quais dados entram nos testes;
- onde cada hipótese pode ser substituída ou calibrada.

Este não é um relatório de calibração histórica. Os dois World Packs atuais são
fixtures sintéticas. Uma fórmula inspirada em literatura não torna seus
coeficientes automaticamente válidos para qualquer lugar ou período histórico.

## 1. Classes de evidência

Cada contrato pertence a uma destas classes:

| Classe | Significado |
|---|---|
| A | Identidade, conservação ou operador matemático forte. |
| B | Modelo científico ou empírico consolidado dentro de hipóteses conhecidas. |
| C | Estrutura científica adaptada a sociedades históricas e ainda dependente de calibração. |
| D | Contrato simulacional explícito, testável e versionado; não é uma lei científica. |

As fórmulas abaixo indicam sua classe. Combinações como `B/D` significam que a
forma geral possui base científica, mas sua ligação concreta ao motor e seus
coeficientes são escolhas de engenharia.

## 2. Notação, unidades e quantização

- `ppm` significa partes por milhão: `1.000.000 = 1`.
- `kcal_thousands` significa milhares de quilocalorias.
- áreas de assentamentos usam milésimos de km².
- preços, custos e outras grandezas com sufixo `milli` usam milésimos da unidade.
- o tick causal atual corresponde a um ano.
- `clamp(x,a,b) = min(max(x,a),b)`.
- `mul_ppm(x,p) = floor(x*p/1.000.000)`.
- `ratio_ppm(a,b) = floor(1.000.000*a/b)` para entradas positivas.

O estado autoritativo é inteiro. Exponenciais, logaritmos e potências são
calculados em ponto flutuante e quantizados explicitamente antes de entrar no
estado. Isso torna a política numérica observável e reproduzível.

## 3. Meta-calibração K

Os controles `K` alteram parâmetros, nunca estoques, identidades, IDs ou
resultados emergentes diretamente.

Para um parâmetro positivo `theta`:

```text
theta_effective = theta_base * K^w
```

Para um parâmetro limitado `p in (0,1)`:

```text
logit(p_effective) = logit(p_base) + w*ln(K)
p_effective = sigmoid(logit(p_effective))
```

Zero e um permanecem fronteiras fixas. `K = 1` preserva exatamente o baseline.
Os grupos atuais são agricultura, armazenamento, demografia, migração,
urbanização, produção, comércio, transporte, conhecimento, Estado e relações.
Todos estão em `1.000.000 ppm`. A sensibilidade relacional e política inicial
usa `w = 0,5`. Este contrato é classe D.

## 4. Aleatoriedade determinística

Eventos discretos usam uma função pseudoaleatória das coordenadas causais:

```text
draw = RNG(seed, system_id, entity_id, tick, event_counter)
```

IDs arbitrários do dataset não determinam o sorteio. Para converter uma
expectativa fracionária em contagem:

```text
expected = people * probability
count = floor(expected) + Bernoulli(frac(expected))
```

Descoberta e perda de conhecimento comparam a mesma classe de draw a uma
probabilidade em ppm. Trata-se de um contrato D de reprodutibilidade, validado
por replay no mesmo processo e entre processos.

## 5. Energia, alimento e produção

### 5.1 Necessidade energética

Classe A/D:

```text
Need = 365/1000 * (1600*children + 2300*adults + 1900*elders)
```

O resultado está em `kcal_thousands/ano`. Os valores diários são priors
sintéticos por coorte, não recomendações nutricionais históricas calibradas.

### 5.2 Estoque e deterioração

Classe A para o balanço e B/C para a sobrevivência exponencial:

```text
retained_fraction = exp(-spoilage_hazard)
retained = stock * retained_fraction
spoilage = stock - retained
stock_next = retained + production + imports - exports - consumption
```

O hazard-base anual é `0,08`. Proteção de estoque reduz o hazard em vez de
apagar perdas. Toda saída física é contabilizada.

### 5.3 Produção limitada por ambiente e trabalho

Classe A/D, baseada em gargalo:

```text
physical_potential = bioproductive_kcal_year / 1000
managed = min(physical_potential,
              physical_potential*harvest_fraction + capability_gain)
workers_needed = ceil(managed / output_per_worker)
labor_factor = min(1, agricultural_workers/workers_needed)
production = managed * labor_factor
```

O baseline usa fração de colheita `0,70` e produção plena de `15.000
kcal_thousands` por trabalhador. A capacidade ambiental é entrada do World
Pack; ela não é população máxima. No M9.2, o efeito tecnológico direto aumenta
o potencial manejado, mas é limitado ao potencial físico estático. Assim, com
trabalho suficiente, seu ganho máximo sobre o manejo sem capacidade é
`1/0,70 - 1 = 42,86%`. Esse teto é uma decisão de engenharia atual, não
estimativa histórica de irrigação ou de outra tecnologia.

### 5.4 Efeito social e político no trabalho

Classe D:

```text
M_work = clamp(1
  + 0.50*cooperation - 0.25*insecurity
  + 0.35*political_coordination - 0.30*imposition_pressure,
  0.25, 2.00)

output_per_worker = base_output_per_worker * M_work
```

Os quatro sinais vêm de mecanismos separados. Nenhum deles cria produção sem
potencial ambiental e trabalho.

## 6. Trabalho, comércio e preços

### 6.1 Conservação do trabalho

Classe A/D:

```text
available_labor = adults * 0.70
available = agriculture + market + knowledge + administration + other
```

Sem mercado, agricultura recebe `0,85` do trabalho disponível. Com mercado,
recebe `0,70`; mercado e conhecimento recebem `0,10` cada, administração
`0,05`, e o restante fica em outras atividades.

Esse é um contrato temporário, não uma definição histórica de população ativa.
Ele omite trabalho de crianças e idosos, cuidado, trabalho doméstico, variação
por tarefa e curso de vida, saúde, sexo, gênero, estação e aprendizagem. O ADR
0029 reserva sua substituição por perfis específicos de população:

```text
L_d = sum(g,a,s,r,q,
  P[g,a,s,r] * participation[g,a,s,r,d,q]
  * time_share[g,a,s,r,d,q] * health[g,a,s,d]
  * skill[g,a,s,r,d] * tool_access[g,a,s,r,d])

sum_d(time_share[g,a,s,r,d,q]) + recovery_share <= 1
```

`s` registra sexo quando conhecido; `r` registra organização social de papéis,
inclusive gênero, sem confundir um com o outro. As curvas serão entradas
calibráveis do World Pack, não constantes universais. Trabalho de cuidado,
doméstico e de subsistência participa do orçamento mesmo quando não passa por
mercado. Até essa migração, `0,70` permanece classe D e não deve ser interpretado
como estimativa de nenhuma sociedade real.

A forma mínima planejada é classe C/D: observações sustentam que participação,
habilidade e produtividade variam com idade, tarefa e população; interpolação,
quantização e coeficientes concretos continuam contratos D até calibração. Para
cada fator `f` haverá pontos `(idade, valor)` no World Pack:

```text
f(x) = f_i + (f_(i+1)-f_i)*(x-a_i)/(a_(i+1)-a_i), a_i <= x <= a_(i+1)

capacity[g,d] = sum_x P[g,x] * participation[g,d](x)
  * time[g,d](x) * productivity[g,d](x)
```

Não existe idade ativa no código. Agricultura, cuidado, artesanato, transporte,
administração ou aprendizagem podem possuir curvas distintas, inclusive dentro
da mesma população. O perfil pode descrever trabalho infantil documentado em
uma economia pré-industrial, mas não presume sua presença, segurança ou igual
produtividade em outro contexto.

### 6.2 Rotas e perdas

Classe A para conservação e B/C para sobrevivência exponencial:

```text
shipment = min(origin_surplus, destination_deficit, route_capacity)
retained = exp(-transport_hazard_per_minute * travel_minutes)
delivered = shipment * retained
loss = shipment - delivered
```

O baseline usa capacidade `100.000 kcal_thousands` e hazard `0,000010` por
minuto. Rotas de duas arestas aplicam conservação e perda em cada aresta.

### 6.3 Preço por excesso de demanda

Classe C/D, forma de tâtonnement:

```text
excess = clamp((required - available)/max(available,1), -2, 2)
price_next = clamp(price * exp(kappa*excess), 0.250, 4.000)
```

O baseline usa `kappa = 0,15`. O preço é um sinal local; não cria nem destrói
alimento e ainda não representa moeda, renda ou orçamento.

## 7. Demografia e migração

### 7.1 Cohort-component

Classe B:

```text
children_next = surviving_children - aged_to_adult + births
adults_next   = surviving_adults + aged_to_adult - aged_to_elder
elders_next   = surviving_elders + aged_to_elder
population_next = population + births - deaths + immigration - emigration
```

A distribuição inicial é `30%` crianças, `60%` adultos e `10%` idosos. As
transições anuais usam `1/15` das crianças sobreviventes e `1/35` dos adultos
sobreviventes. Migração conserva pessoas por coorte.

### 7.2 Nascimentos

Classe C/D:

```text
reproductive_females = surviving_adults * 0.50
births_expected = reproductive_females * 0.08
```

A contagem usa arredondamento estocástico determinístico. `0,08` é uma ASFR
sintética anual agregada, não uma estimativa para uma sociedade histórica.

### 7.3 Mortalidade por hazard

Classe B/C:

```text
h_nutrition = h_age * exp(2.5*(1 - clamp(FAR,0,1)))
h_social = h_nutrition * exp(0.20*insecurity - 0.45*cooperation)
h_total = h_social * exp(0.25*imposition - 0.30*coordination)
p_death = 1 - exp(-h_total)
```

Hazards-base: crianças `0,02`, adultos `0,01`, idosos `0,08` por ano. `FAR` é
a razão de adequação alimentar. Os coeficientes são priors de engenharia e
passam por seus respectivos `K`; somente a forma de hazard proporcional tem
fundamentação estatística geral.

Não existe atualmente mortalidade urbana direta. Densidade só poderá alterar
doença após estado explícito de patógeno, exposição, transmissão, saneamento,
imunidade e riscos específicos por idade.

### 7.4 Migração por pressão alimentar

Classe D:

```text
if FAR < 0.90:
    rate = 0.15 * (0.90 - FAR)/0.90
    migrants = population * rate
destination_score = bioproductivity/(destination_population + 1000)
                    - generalized_cost
```

Somente arestas declaradas são candidatas. O modelo atual é deliberadamente
menor que modelos gravitacionais, radiation ou random utility.

## 8. Formação e escala dos assentamentos

### 8.1 Surgimento e concentração

Classe D. Um assentamento exige ao menos 10 pessoas, produção positiva, conexão
de mobilidade e dois anos consecutivos de qualificação. Sua população inicial é
`20%` da população da célula. Havendo alimento suficiente, `5%` da população
ainda dispersa se concentra por ano.

### 8.2 Área ocupada

Classe B/D:

```text
A_s = A_ref * (N_s/N_ref)^alpha
A_ref = N_ref/density_ref
N_ref = 1000
density_ref = 1000 pessoas/km2
alpha = 2/3
```

`alpha = 2/3` é um prior derivado do caso teórico bidimensional de Bettencourt,
não um expoente universal para assentamentos pré-modernos.

### 8.3 Intensidade local, contato e ritmo

Classe B/D:

```text
density_signal_s = density_s/(density_s + density_ref)
local_s = density_signal_s * (0.25 + 0.75*mean_reach_s)

movement_ij = trade_ij + migration_ij - trade_ij*migration_ij
raw_ij = sqrt(local_i*local_j) * accessibility_ij
         * (0.50 + 0.50*movement_ij)
contact_ij = raw_ij/(raw_ij + 0.05)

pace_s = clamp((N_s/1000)^(1/6), 0.25, 4.00)
pace_ij = sqrt(pace_i*pace_j)
```

O contato é neutro quanto à valência: amplia oportunidades cooperativas e
insegurança. O ritmo acelera adoção, não descoberta automática. O valor `0,05`
da meia-saturação foi escolhido para manter uma ablação mensurável nos fixtures;
não é uma medição histórica.

## 9. Conhecimento, instituições e capacidades

### 9.1 Descoberta e adoção

Classe C/D:

```text
p_discovery = clamp(base_hazard + specialists*0.005, 0, 1)
innovation = external_diffusion + initial_discovery_impulse
imitation = imitation_rate * adoption
adoption_rate = clamp((innovation + imitation)*local_pace, 0, 1)
gain = (1 - adoption)*adoption_rate
adoption_next = adoption + gain
```

Pré-requisitos são duros e locais. Difusão externa exige troca realizada com
um assentamento que já adotou a mesma definição. O impulso inicial após
descoberta é `0,10`.

### 9.2 Perda e institucionalização

Classe D:

```text
shortage = (minimum_specialists - specialists)/minimum_specialists
p_loss = base_loss * shortage * (1 - preservation_capability)
loss = adoption * 0.20

institution_capacity = min(knowledge_adoption,
                           administrators/minimum_administrators)
```

Sem institucionalização, a probabilidade de perda dobra. Uma instituição exige
adoção, administradores suficientes e dois anos consecutivos. Ela é capacidade
organizada local, não um Estado.

### 9.3 Conhecimento contextual vira capacidade

Classe D:

```text
context_e = (1 - wI_e - wS_e) + wI_e*institution + wS_e*practice
u_e = base_effect_e * adoption_e * context_e
capability_sc = 1 - product_e(1 - u_e)
```

Aplicações práticas também usam complemento-produto:

```text
application_sm = 1 - product_c(1 - capability_sc*maximum_effect_cm)
```

Assim, “escrita”, “contagem” ou qualquer rótulo interpretativo não funciona
como unlock. O World Pack fornece relações genéricas entre conhecimento,
capacidade e mecanismo; o motor calcula adoção e prática local.

## 10. Relações sociais e aglutinação

### 10.1 Observações materiais

Classe A/D:

```text
accessibility_ij = 1000/(1000 + minimum_path_cost_ij)
trade_ij = delivered_food_ij/(need_i + need_j)
migration_ij = pair_movements/(population_i + population_j)
similarity(a,b) = 1 - abs(a-b)/scale
knowledge_overlap = mean_k(min(adoption_ik, adoption_jk))
```

Caminhos relacionais têm no máximo duas arestas no contrato atual.

### 10.2 Memória, tensão e aglutinação

Classe D:

```text
trust_next = 0.90*trust
             + observed_movement*effective_contact*(0.10*pair_pace)

tension = mean(1-accessibility, 1-price_convergence,
               conflict_memory, expected_extraction)

positive = mean(accessibility, trade, migration, food_similarity,
                price_convergence, knowledge_overlap, coordination_overlap,
                trust, kinship, language, custom, symbolic_affinity,
                ritual_contact, common_threat)

agglutination = positive*(1-tension)
cooperation = agglutination*effective_contact
insecurity = mean(conflict_memory,expected_extraction)
             *(1-trust)*effective_contact
```

Os oito contextos sociais vêm do dataset como canais separados. Eles não são
um escore de religião, cultura, povo ou governo. Esses nomes pertencem a uma
interpretação posterior do Sentinel.

## 11. Influência distribuída e centralização

Classe D, informada por medidas de redes:

```text
E_i = mean(population_share, export_share, coordination, information,
           administration, institution_support,
           interaction_weighted_relation_support)

T_i = E_i^3 / sum_j(E_j^3)
Q_i(t) = normalize(0.90*Q_i(t-1) + 0.10*T_i(t))

H_norm = -sum_i(Q_i*ln(Q_i))/ln(number_of_sources)
centralization = 1 - H_norm
```

O maior `Q_i` é apenas a fonte dominante naquele tick. Não cria líder, cargo ou
polity. Para cada assentamento, centralização, alinhamento, capacidade do polo,
tensão, extração esperada e velocidade de concentração produzem dois sinais
independentes: coordenação política e pressão de imposição.

### 11.1 Composição conservada e legitimidade por grupo local

Cada linha populacional inicial define um grupo de proveniência estável. O
identificador não implica etnia, religião, classe, nação ou facção. Nascimentos
e mortes agregados são repartidos proporcionalmente; a migração transfere a
mesma quantidade entre origem e destino. O resto inteiro vai deterministicamente
ao último grupo presente, preservando exatamente:

```text
sum_g population(g,c,t) = aggregate_population(c,t)
sum_c,g population(g,c,t) = aggregate_population_world(t)
```

Classe D, informada por estudos de legitimidade e justiça procedimental. Cada
constituinte `i=(s,g)` une um assentamento `s` a um grupo presente `g`:

```text
performance_i = mean(raw_coordination_i, food_adequacy_i, cooperation_i)
local_share_i = group_population_i/settlement_population_s
political_share_i = settlement_influence_s*local_share_i
population_share_g = group_population_world_g/population_world
participation_i = min(1, political_share_i/population_share_g)
procedure_i = mean(participation_i, trust_to_dominant_s,
                   1-expected_extraction_i, 1-centralization_change)
symbolic_i = mean(origin_affinity_to_dominant_g,
                  origin_ritual_contact_to_dominant_g)
burden_i = mean(raw_pressure_i, expected_extraction_i, tension_i)

autonomy_loss_i = centralization*(1-participation_i)
political_inequality_i = centralization
                         * max(0, population_share_g-political_share_i)

positive_i = mean(performance_i, procedure_i,
                  participation_i, symbolic_i)
cost_i = mean(burden_i, autonomy_loss_i, political_inequality_i)
target_legitimacy_i = positive_i*(1-cost_i/2)
legitimacy_i(t) = 0.90*legitimacy_i(t-1) + 0.10*target_legitimacy_i(t)
```

A primeira observação inicializa o estoque diretamente no alvo. Feedback:

```text
grievance_i = mean(burden_i, autonomy_loss_i,
                   political_inequality_i, rule_change_i)
              *(1-legitimacy_i)
compliance_i = legitimacy_i*(1-grievance_i)
resistance_i = centralization*grievance_i

effective_coordination_i = raw_coordination_i
    *(0.50 + 0.50*compliance_i)
effective_pressure_i = complement(raw_pressure_i, 0.25*resistance_i)
```

Legitimidade não apaga a carga objetiva. Ela regula a realização dos benefícios
de coordenação, enquanto agravo sob concentração gera resistência adicional.
O feedback de todos os grupos de um assentamento é agregado pela população
antes de alcançar o barramento político. Nenhum valor ou limiar cria Estado,
governo, religião, povo, líder, facção ou rebelião. ADR 0020 reserva uma cadeia
posterior de agravo, preferência expressa, mobilização, organização, cisão e
transferência conservada de membros. ADR 0021 exige antes uma camada dirigida
e multidomínio de cooperação, rivalidade e neutralidade entre grupos, seguida
por alinhamentos de coalizão multigrupo.

### 11.2 Relações dirigidas entre grupos

Classe C/D para a decomposição relacional e D para os coeficientes. Para cada
par ordenado de grupos vivos `(g,h)`, a exposição física é a acessibilidade
máxima entre as células ocupadas por `h`, ponderada pela distribuição atual de
`g`. Co-residência vale `1`; fora dela, somente o grafo esparso declarado, com
no máximo duas arestas no contrato atual, pode gerar exposição.

```text
stress_g = weighted_mean_c(P[g,c] * (1 - min(FAR_c,1)))

material_target = exposure * mean(common_threat, shared_stress,
                                  1-extraction)
social_target = exposure * affinity * (1-conflict_memory)
political_target = exposure * common_threat * (1-extraction)
resource_rival_target = exposure * mean(shared_stress, extraction)
political_rival_target = exposure * mean(conflict_memory, extraction)

stock_next = 0.90*stock_previous + 0.10*target
cooperation = mean(material, social, political)
rivalry = mean(resource_rivalry, political_rivalry)
```

Afinidade é a média dos cinco canais de parentesco, língua, costume,
alinhamento simbólico e contato ritual dos contextos de origem. Esses canais
são priors sintéticos, não identidades substantivas. Cooperação e rivalidade
são estoques independentes: podem coexistir e não somam obrigatoriamente um.
Ausência de exposição é “não observado”, nunca neutralidade.

O feedback causal é `0,25*cooperation` e `0,25*rivalry`, repartido pelas células
ocupadas pelo grupo-fonte. Ele entra no barramento relacional e afeta trabalho
e mortalidade no tick seguinte. Potencial ambiental, alimento conservado e
rotas físicas continuam sendo tetos anteriores ao efeito social.

### 11.3 Excedente corrente e capital de capacidade

Classe A/D para os balanços e D para alocação, saturação e coeficientes. Como o
motor ainda não possui madeira, argila, metal, moeda, crédito ou tesouro, o
estoque implementado mede trabalhador-anos de capacidade organizada. Não é
capital físico genérico.

```text
F_s = max(0, production_s + delivered_imports_s
             - exports_s - annual_food_need_s)

L_nonag = labor_market + labor_knowledge
           + labor_administration + labor_other
L_food = min(L_nonag, floor(F_s/adult_annual_food_need))

enabling = mean(cooperation, political_coordination,
                local_compliance, 1-local_resistance)
realization = 0.50 + 0.50*enabling
I_total = floor(L_food*realization)
```

A necessidade anual já alimenta todos os trabalhadores. `F_s` apenas prova que
o fluxo corrente consegue sustentar especialização; ele não é consumido outra
vez nem convertido em materiais. O estoque alimentar físico permanece no
balanço M3. `I_total` é repartido exatamente conforme o trabalho não agrícola:
mercado, conhecimento e administração seguem suas alocações; `other` é dividido
em `0,60` produtivo e `0,40` preservação.

```text
sum_d I_d = I_total
K_d(t+1) = floor(0.90*K_d(t)) + I_d
effect_d = maximum_d * K_d/(K_d + 100)
```

Os máximos são `0,15` produtivo, `0,20` preservação, `0,20` capacidade de rota,
`0,15` retenção no transporte, `0,25` conhecimento e `0,20` administração. Os
quatro primeiros compõem por complemento as capacidades já existentes.
Produção continua limitada pelo potencial ambiental; intercâmbio continua
limitado às rotas declaradas; conhecimento desconhecido continua impossível;
instituição continua exigindo conhecimento e administradores reais.

Participação local e concentração de influência são expostas como evidência de
inclusão e concentração na alocação, mas ainda não constituem propriedade,
tributação ou direito decisório. ADR 0027 exige uma matriz futura de controle
por grupo/instituição. ADR 0028 reserva pessoas rastreadas, impacto,
reconhecimento e memória, sempre conservando população.

## 12. Ordem causal anual

O estado usa atrasos explícitos para evitar ciclos algébricos. A ordem atual é:

```text
capability applications from t-1
-> political and relational signals from t-1
-> labor, food, trade, consumption, demography, migration, settlements
-> knowledge and institutions
-> capabilities
-> relations, contact and pace
-> directed multigroup relation stocks and one-tick feedback
-> distributed influence and centralization
-> conserved group composition
-> group-specific legitimacy, compliance and resistance
-> current-flow surplus, exact worker-year allocation and capital stocks
-> capital support published for t+1
-> commit/snapshot
```

Uma capacidade ou relação precisa existir antes de produzir efeito físico no
tick seguinte. Testes de ablação desligam consumidores sem apagar observações,
permitindo verificar fechamento causal.

## 13. Parâmetros globais do baseline M9.2

| Família | Parâmetro | Valor inicial |
|---|---|---:|
| alimento | fração colhida | 0,70 |
| alimento | hazard anual de deterioração | 0,08 |
| alimento | estoque inicial | 60 dias |
| nutrição | criança/adulto/idoso | 1600 / 2300 / 1900 kcal/dia |
| demografia | frações iniciais criança/adulto/idoso | 0,30 / 0,60 / 0,10 |
| demografia | fração feminina agregada | 0,50 |
| demografia | hazards criança/adulto/idoso | 0,02 / 0,01 / 0,08 ano⁻¹ |
| demografia | beta nutricional | 2,50 |
| demografia | ASFR adulta | 0,08 ano⁻¹ |
| migração | gatilho FAR / taxa máxima | 0,90 / 0,15 |
| trabalho | participação adulta | 0,70 |
| produção | saída plena por trabalhador | 15.000 kcal_thousands |
| transporte | capacidade / hazard por minuto | 100.000 / 0,000010 |
| mercado | kappa / preço mínimo / máximo | 0,15 / 0,250 / 4,000 |
| assentamento | mínimo / persistência | 10 pessoas / 2 anos |
| assentamento | concentração inicial / anual | 0,20 / 0,05 |
| urbano | N_ref / densidade_ref | 1000 / 1000 pessoas/km² |
| urbano | alpha área / delta ritmo | 2/3 / 1/6 |
| interação | piso local / piso movimento / meia-saturação | 0,25 / 0,50 / 0,05 |
| confiança | retenção / aprendizagem | 0,90 / 0,10 |
| conhecimento | adoção inicial / perda realizada | 0,10 / 0,20 |
| influência | memória / expoente de evidência | 0,90 / 3,00 |
| legitimidade | memória / piso de coordenação | 0,90 / 0,50 |
| resistência | peso do feedback causal | 0,25 |
| relações multigrupo | retenção de memória | 0,90 |
| relações multigrupo | peso do feedback causal | 0,25 |
| capital de capacidade | retenção anual | 0,90 |
| capital de capacidade | meia-saturação | 100 trabalhador-anos |
| capital de capacidade | divisão produtivo/preservação de `other` | 0,60 / 0,40 |
| capital de capacidade | efeitos máximos prod./preserv./rota/transporte | 0,15 / 0,20 / 0,20 / 0,15 |
| capital de capacidade | efeitos máximos conhecimento/administração | 0,25 / 0,20 |

Pesos sociais e políticos aparecem junto das fórmulas correspondentes. Valores
específicos de conhecimentos, instituições, capacidades, células, recursos e
relações pertencem aos World Packs, não a esta tabela global.

## 14. Dados usados atualmente

### 14.1 Synthetic Minimal

- Fonte exata: [`packs/synthetic-minimal/world.json`](packs/synthetic-minimal/world.json)
- Manifesto: [`packs/synthetic-minimal/manifest.json`](packs/synthetic-minimal/manifest.json)
- Licença: CC0-1.0.
- Proveniência: fixture determinística escrita pelo projeto, sem pretensão
  histórica.
- Dimensão: grade 3x2, 6 células, 2 populações iniciais, 10 arestas, 2
  conhecimentos, 1 instituição, 6 efeitos de capacidade, 5 aplicações e 1
  contexto relacional.
- População inicial: 1.600 pessoas.
- Hash de dados BLAKE2b-256:
  `6de0865aaeb4fcbe7e55ddb0dfebe104ba8d6084bf3662ae50d219ce6a9da493`.

### 14.2 Babylonia-Inspired Alluvial Slice

- Fonte exata: [`packs/babylonia-inspired/world.json`](packs/babylonia-inspired/world.json)
- Manifesto: [`packs/babylonia-inspired/manifest.json`](packs/babylonia-inspired/manifest.json)
- Mapeamento de evidência: [`packs/babylonia-inspired/README.md`](packs/babylonia-inspired/README.md)
- Licença: CC0-1.0.
- Proveniência: fixture sintética inspirada em restrições aluviais da
  Mesopotâmia; não é reconstrução da Babilônia.
- Dimensão: grade 3x3, 9 células, 6 populações iniciais, 24 arestas, 3
  conhecimentos, 2 instituições, 9 efeitos de capacidade, 5 aplicações e 10
  contextos relacionais.
- População inicial: 6.400 pessoas.
- Hash de dados BLAKE2b-256:
  `ef12501dd95f44e24c4227d5d0d9db188c9148ea89ba8db79418c7254247a5ef`.

Todos os valores numéricos de geografia, mobilidade, conhecimento e relações
estão nos JSONs acima. Eles são mantidos ali, em vez de duplicados neste texto,
para que hash, parser, simulação e leitor humano apontem para a mesma fonte.

## 15. Referências científicas e metodológicas usadas

A bibliografia geral, incluindo referências reservadas para etapas futuras e o
estado de uso de cada obra, está em [`BIBLIOGRAPHY.md`](BIBLIOGRAPHY.md). Esta
seção mantém apenas o subconjunto diretamente ligado ao motor M9.2.

### Demografia, hazard e sobrevivência

1. United Nations, Population Division. Metodologia cohort-component usada nas
   projeções populacionais. A implementação adota a identidade por coortes, mas
   não os parâmetros demográficos da ONU:
   <https://www.un.org/development/desa/pd/content/world-population-prospects-2024>.
2. Cox, D. R. (1972). *Regression Models and Life-Tables*. A forma
   proporcional inspira os multiplicadores de risco; os coeficientes do FK são
   sintéticos: <https://doi.org/10.1111/j.2517-6161.1972.tb00899.x>.
3. Davenport, R. J. (2021). *Mortality, migration and epidemiological change
   in English cities, 1600–1870*. Sustenta a decisão de não reduzir mortalidade
   urbana a tamanho populacional: <https://doi.org/10.1016/j.ijpp.2021.05.001>.

### Cidades, interação e escala

4. Bettencourt, L. M. A. et al. (2007). *Growth, innovation, scaling, and the
   pace of life in cities*: <https://doi.org/10.1073/pnas.0610172104>.
5. Bettencourt, L. M. A. (2013). *The Origins of Scaling in Cities*. Base do
   modelo de oportunidades locais `N²/A` e dos priors teóricos `2/3` e `1/6`:
   <https://doi.org/10.1126/science.1235823>.
6. Ortman, S. G. et al. (2015). *Settlement scaling and increasing returns in
   an ancient society*. Referência para a possibilidade de scaling fora de
   cidades modernas; não calibra os fixtures atuais:
   <https://doi.org/10.1126/sciadv.1400066>.

### Redes, influência e coordenação

7. Shannon, C. E. (1948). *A Mathematical Theory of Communication*. Fonte da
   entropia usada para medir concentração da distribuição de influência:
   <https://doi.org/10.1002/j.1538-7305.1948.tb01338.x>.
8. Freeman, L. C. (1978/1979). *Centrality in Social Networks: Conceptual
   Clarification*. Apoia a distinção entre centralidade individual e
   centralização da rede: <https://doi.org/10.1016/0378-8733(78)90021-7>.
9. De Cremer, D.; van Dijk, E. (2011). *Centralized sanctioning and legitimate
   authority promote cooperation in humans*. Evidência para separar
   coordenação, autoridade legítima e custos da centralização:
   <https://pmc.ncbi.nlm.nih.gov/articles/PMC3131358/>.

### Base histórica do fixture aluvial

10. Charpin, D. *La politique hydraulique des rois paléo-babyloniens*:
    <https://www.cambridge.org/core/services/aop-cambridge-core/content/view/894755C5A9CCC379418E27B88566CA03/S0395264900034569a.pdf/la-politique-hydraulique-des-rois-paleo-babyloniens.pdf>.
11. Joannès, F. *Les droits sur l’eau en Babylonie récente*:
    <https://www.cambridge.org/core/journals/annales-histoire-sciences-sociales/article/les-droits-surleau-en-babylonie-recente/02B10D108B55270032835E9F3A7F3B97>.
12. Jursa, M. *Cuneiform Writing in Neo-Babylonian Temple Communities*:
    <https://academic.oup.com/edited-volume/27992/chapter-abstract/211698375>.
13. Waerzeggers, C. *The Pious King: Royal Patronage of Temples*:
    <https://academic.oup.com/edited-volume/27992/chapter-abstract/211713903>.
14. *The City of Babylon*, capítulo *Land and Peoples*:
    <https://www.cambridge.org/core/books/abs/city-of-babylon/land-and-peoples/CF620E7DF0F8F20D4EED6CB9376D3F10>.
15. Lawrence, D. et al. *Hubs and upstarts: pathways to urbanism in the northern
    Fertile Crescent*:
    <https://www.cambridge.org/core/journals/antiquity/article/hubs-and-upstarts-pathways-to-urbanism-in-the-northern-fertile-crescent/C6EF072AF89E57B79532EB1551CA7EE5>.

Essas seis fontes históricas justificam somente o mapeamento qualitativo de
irrigação, transporte fluvial, coordenação, registro e autoridade heterogênea.
Elas não validam os números das células ou dos contextos relacionais.

## 16. Modelos catalogados, mas ainda não implementados

O catálogo de pesquisa também considera FAO-56 Penman-Monteith, resposta de
rendimento à água FAO-33, RUSLE, crescimento logístico de recursos, matrizes de
Leslie completas, modelos gravitacional e radiation de migração, random utility,
Cobb-Douglas, CES, Leontief, curva de Wright, structural gravity, Gini, Palma,
SIR/SEIR, Bass diffusion, Weibull, capacidade fiscal, mobilização, organização,
cisão de facções, rebelião e Lanchester.

Eles são candidatos, não dependências silenciosas do M9.2. Só devem migrar para
as seções implementadas quando houver estado causal, unidades, parâmetros,
proveniência, invariantes, testes e uma versão de fórmula correspondente.

### 16.1 Contrato científico reservado para mobilização multigrupo

ADR 0022 fixa o contrato anterior à implementação. População demográfica por
proveniência `P[g,c,t]` e adesão política são dimensões distintas. Em cada
episódio, pessoas não comprometidas e membros das coalizões devem particionar
exatamente a população, sem criar pessoas:

```text
P[g,c,t] = U[g,c,e,t] + sum_q M[g,c,q,e,t]
```

As relações serão dirigidas e multidomínio, separando exposição `E`, cooperação
`C` e rivalidade `R`. Cooperação e rivalidade não são complementos. Isenção será
postura explícita diante de uma coalizão/episódio observado; ausência de contato
continua sendo desconhecida, não neutralidade.

A família matemática candidata para mobilização é um hazard limitado:

```text
lambda_mob = lambda_0 * F(grievance, expressed_support,
                           organization, resources, opportunity,
                           threshold_distribution)
                         * attenuation(risk_and_repression)
p_mob = 1-exp(-lambda_mob*dt)
```

Essa família ainda não participa do motor e não possui coeficientes adotados.
Antes disso serão necessários estado observável, proveniência dos parâmetros,
testes de conservação, monotonicidade, sensibilidade da distribuição de
limiares, ablações de consumidores e validação histórica fora da amostra.

### 16.2 Autoridade estatal e influência plural

ADR 0023 estabelece que uma futura estrutura reconhecida como Estado concede
vantagem assimétrica ao grupo ou coalizão governante, mas não controle total.
Autoridade legal, poder material, agenda, veto, alcance administrativo e
legitimidade permanecem dimensões separadas e específicas por domínio:

```text
J[g,d] = autoridade de-jure
F[g,d] = influência de-facto
A[g,d] = controle de agenda
V[g,d] = capacidade pivotal ou de veto
B[g,d] = alcance administrativo
L[g,d] = legitimidade e cumprimento esperado
```

Uma futura distribuição de influência deverá ser normalizada sobre todos os
grupos relevantes. A coalizão governante pode concentrar a maior parcela, mas
as demais preservam influência por população, produção, conhecimento, redes,
administração, logística, coalizões, resistência e saída. Nenhum peso está
adotado até haver uma regra decisória e dados apropriados.

Decisão e execução também não serão colapsadas:

```text
proposta -> agenda -> decisão/veto -> comando
         -> transmissão administrativa -> resposta local
         -> efeito material realizado
```

Portanto, maior complexidade pode aumentar a capacidade de mandar e executar,
mas não cria obediência automática nem remove barganha, mediação, evasão e
resistência dos outros grupos.

### 16.3 Transformação natural e produtividade regional

ADR 0024 reserva a substituição do teto ambiental estático por uma distinção
entre ambiente basal e paisagem mutável. A futura produção será agregada por
área e cultura:

```text
production(crop,c,t) = harvested_area(crop,c,t)
                       * potential_yield(crop,c,t)
                       * F_water * F_soil * F_nutrients
                       * F_temperature * F_pests * F_management
```

Tecnologia atuará por construção, operação e manutenção de estoques físicos —
por exemplo irrigação, drenagem, terraços e estradas — e não por um bônus direto
desvinculado de trabalho e materiais. Água, nutrientes, sal e solo exigirão
balanços conservados. A relação FAO candidata para déficit hídrico será:

```text
1-Y_actual/Y_max = K_y*(1-ET_actual/ET_max)
```

O efeito não possui percentual universal: depende do gargalo inicial, cultura,
solo, clima, área, trabalho, organização e manutenção. Irrigação pode elevar
fortemente uma zona limitada por água e, sem drenagem adequada, reduzir a
produtividade futura por salinização. Nenhum coeficiente novo participa ainda
do motor.
Produtividade regional futura será um vetor — alimento, pasto, biomassa, pesca,
extração, energia, transporte, manufatura e resiliência sanitária — porque uma
transformação pode beneficiar um domínio e degradar outro.

### 16.4 Envelope geofísico duro

ADR 0025 determina que tecnologia altera acesso e eficiência, nunca a
conservação física. Para cada material futuro:

```text
stock(t+1) = stock(t) + renewal + inflow
             - extraction - outflow - irreversible_loss
```

A ordem causal obrigatória será disponibilidade geofísica, fração tecnicamente
acessível, capacidade construída, utilização por energia/trabalho/organização,
saída útil entregue e, somente então, distribuição social. Chuva, vazão,
recarga, estoque, distância, relevo, profundidade, qualidade e capacidade de
rota limitam o resultado antes de qualquer multiplicador socioeconômico.

Uma região hiperárida pode receber água transferida ou dessalinizada e alcançar
alta produção local, mas continua naturalmente pobre em água e deve pagar
fonte, energia, materiais, infraestrutura, manutenção, perdas e resíduos. Isso
não a torna geofisicamente mais favorável que uma região aluvial. Retirada acima
da renovação é depleção de estoque, não produtividade renovável.

## 17. Evidência computacional

- Invariantes e regressões: [`tests/run_all.sh`](tests/run_all.sh).
- Fechamento causal: [`CAUSAL_CLOSURE.md`](CAUSAL_CLOSURE.md).
- Decisões e limitações: [`adr/README.md`](adr/README.md).
- Baselines de desempenho: [`benchmarks/`](benchmarks/).
- Resultado M8.1 e ablação interacional:
  [`benchmarks/M8_1_BASELINE.md`](benchmarks/M8_1_BASELINE.md).
- Resultado M8.2 e ablação de legitimidade:
  [`benchmarks/M8_2_BASELINE.md`](benchmarks/M8_2_BASELINE.md).
- Resultado M9.0, conservação de grupos e legitimidade por composição:
  [`benchmarks/M9_0_BASELINE.md`](benchmarks/M9_0_BASELINE.md).
- Resultado M9.1, relações multigrupo dirigidas e ablação causal:
  [`benchmarks/M9_1_BASELINE.md`](benchmarks/M9_1_BASELINE.md).
- Resultado M9.2, excedente, alocação de trabalhador-anos e capital causal:
  [`benchmarks/M9_2_BASELINE.md`](benchmarks/M9_2_BASELINE.md).

Uma fórmula só é considerada integrada quando muda o estado por uma cadeia
causal explícita, preserva os invariantes aplicáveis, participa de determinismo
e replay e possui um contrafactual que neutraliza seus consumidores.

## 18. Como manter este arquivo

Toda nova etapa deve atualizar este documento quando:

1. uma equação passa a alterar estado autoritativo;
2. um parâmetro inicial muda;
3. um dataset ou hash muda;
4. uma fonte científica passa a justificar uma decisão;
5. um modelo antes futuro ganha implementação;
6. uma hipótese é rejeitada por teste ou calibração.

Para cada adição, registrar classe A/B/C/D, fórmula, unidade, domínio, fonte,
parâmetros, versão e teste. Uma escolha D deve continuar sendo chamada de
escolha de engenharia mesmo quando produz resultados plausíveis.
