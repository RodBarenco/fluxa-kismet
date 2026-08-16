# Bibliografia geral de pesquisa

Esta é a bibliografia pública do Fluxa Kismet. Ela reúne as obras consultadas,
citadas ou reservadas como base metodológica desde o início do projeto. A
presença de uma obra nesta lista não significa que sua fórmula já esteja no
motor nem que seus coeficientes tenham sido adotados.

## Como ler o estado de uso

- **I — implementada:** a obra sustenta uma forma matemática ou decisão que já
  participa do estado causal.
- **H — base histórica:** sustenta o mapeamento qualitativo de um World Pack,
  sem validar seus números.
- **A — arquitetural:** sustenta uma separação conceitual ou um limite do
  modelo, não uma equação causal copiada.
- **R — reservada:** referência estudada para uma etapa futura; ainda não é
  implementação.

Os contratos e parâmetros correspondentes estão em
[`MATHEMATICAL_FOUNDATIONS.md`](MATHEMATICAL_FOUNDATIONS.md). ADRs registram a
decisão exata que transformou pesquisa em software.

## Cidades, assentamentos e aglomeração

1. **I — Bettencourt, L. M. A.; Lobo, J.; Helbing, D.; Kühnert, C.; West, G. B.
   (2007).** “Growth, innovation, scaling, and the pace of life in cities.”
   *Proceedings of the National Academy of Sciences*, 104(17), 7301–7306.
   <https://doi.org/10.1073/pnas.0610172104>. Enviado ao projeto também por
   <https://ve42.co/CityPaceScaling>. Sustenta power-law scaling e a separação
   entre infraestrutura sublinear e atividade social superlinear.
2. **I — Bettencourt, L. M. A. (2013).** “The Origins of Scaling in Cities.”
   *Science*, 340(6139), 1438–1441.
   <https://doi.org/10.1126/science.1235823>. Enviado ao projeto também por
   <https://ve42.co/CityScalingOrigins>. Sustenta o modelo local de interação
   `N²/A` e os priors teóricos usados no M8.1.
3. **A/R — Ortman, S. G.; Cabaniss, A. H. F.; Sturm, J. O.; Bettencourt,
   L. M. A. (2015).** “Settlement scaling and increasing returns in an ancient
   society.” *Science Advances*, 1(1), e1400066.
   <https://doi.org/10.1126/sciadv.1400066>. Apoia a investigação de scaling em
   assentamentos antigos, mas não calibra os expoentes atuais.
4. **R — Glaeser, E. L.; Gottlieb, J. D. (2009).** “The Wealth of Cities:
   Agglomeration Economies and Spatial Equilibrium in the United States.”
   *Journal of Economic Literature*, 47(4), 983–1028.
   <https://doi.org/10.1257/jel.47.4.983>.
5. **A — Ribeiro, F. L.; Rybski, D. (2021).** “Mathematical models to explain
   the origin of urban scaling laws.” *Physics Reports*, 933, 1–39.
   <https://doi.org/10.1016/j.physrep.2021.06.002>. A variedade de modelos e
   resultados reforça que não existe um expoente urbano universal.

## Mortalidade, demografia e saúde

6. **I/A — Davenport, R. J. (2021).** “Mortality, migration and epidemiological
   change in English cities, 1600–1870.” *International Journal of
   Paleopathology*, 34, 37–49.
   <https://doi.org/10.1016/j.ijpp.2021.05.001>. Enviado ao projeto também por
   <https://ve42.co/EnglishCityMortality>. Sustenta a decisão de não transformar
   população urbana diretamente em mortalidade genérica.
7. **I — Cox, D. R. (1972).** “Regression Models and Life-Tables.” *Journal of
   the Royal Statistical Society: Series B*, 34(2), 187–220.
   <https://doi.org/10.1111/j.2517-6161.1972.tb00899.x>. Sustenta a forma de
   hazards proporcionais; os coeficientes do FK continuam sintéticos.
8. **I — United Nations, Department of Economic and Social Affairs, Population
   Division.** *World Population Prospects 2024: Methodology*.
   <https://www.un.org/development/desa/pd/content/world-population-prospects-2024>.
   Referência para a contabilidade cohort-component, não para os parâmetros do
   fixture.
9. **I — Leslie, P. H. (1945).** “On the Use of Matrices in Certain Population
   Mathematics.” *Biometrika*, 33(3), 183–212.
   <https://doi.org/10.1093/biomet/33.3.183>. Sustenta a estrutura de renovação
   usada para tornar fertilidade, sobrevivência e transição de coortes
   matematicamente compatíveis; o alvo do fixture continua sintético.
10. **R — Kermack, W. O.; McKendrick, A. G. (1927).** “A Contribution to the
    Mathematical Theory of Epidemics.” *Proceedings of the Royal Society A*,
    115(772), 700–721. <https://doi.org/10.1098/rspa.1927.0118>. Base reservada
    para SIR/SEIR e transmissão explícita.
11. **R — Anderson, R. M.; May, R. M. (1991).** *Infectious Diseases of Humans:
    Dynamics and Control*. Oxford University Press. Base reservada para força
    de infecção, heterogeneidade e limiares epidemiológicos.

## Agricultura, água, solo e ambiente

12. **R — Allen, R. G.; Pereira, L. S.; Raes, D.; Smith, M. (1998).** *Crop
    Evapotranspiration: Guidelines for Computing Crop Water Requirements*.
    FAO Irrigation and Drainage Paper 56.
    <https://www.fao.org/4/x0490e/x0490e00.htm>. Fonte de Penman–Monteith,
    coeficientes de cultura e balanço hídrico. M12.3 implementa o primeiro
    ledger anual conservativo; Penman–Monteith e fases de cultura seguem pendentes.
13. **R — Doorenbos, J.; Kassam, A. H. (1979).** *Yield Response to Water*.
    FAO Irrigation and Drainage Paper 33.
    <https://www.fao.org/4/i2800e/i2800e00.htm>. Fonte da relação entre
    evapotranspiração e rendimento. A forma agregada `Ky` é consumida em M12.3;
    os valores do pack regional continuam priors sintéticos.
13A. **I/A — Steduto, P.; Hsiao, T. C.; Fereres, E.; Raes, D. (2012).**
    *Crop Yield Response to Water*. FAO Irrigation and Drainage Paper 66.
    <https://www.fao.org/4/i2800e/i2800e00.htm>. Sustenta que variabilidade
    hídrica pode alterar produção e que a resposta depende de cultura, estágio
    e manejo. M12.3 implementa a resposta anual agregada; cultura, estágio e
    manejo seguem pendentes e seus coeficientes continuam sintéticos.
13B. **A — Spät, J. et al. (2024).** “Autocorrelation—A Simple Diagnostic for
    Tropical Precipitation Variability in Global Kilometer-Scale Climate
    Models.” *Geophysical Research Letters*, 51, e2024GL108856.
    <https://doi.org/10.1029/2024GL108856>. Sustenta representar persistência
    temporal explicitamente e alerta que autocorrelação varia por região e
    processo; não calibra `rho` do World Pack.
13C. **A — Yeo, I.-Y. et al. (2025).** “Trends and Climate Sensitivity of
    Precipitation Correlation Distances Across the Contiguous U.S.”
    *Geophysical Research Letters*, 52, e2025GL116815.
    <https://doi.org/10.1029/2025GL116815>. Sustenta separar coerência espacial
    de amplitude; não autoriza transportar suas distâncias para a Mesopotâmia.
14. **R — Renard, K. G.; Foster, G. R.; Weesies, G. A.; McCool, D. K.; Yoder,
    D. C. (1997).** *Predicting Soil Erosion by Water: A Guide to Conservation
    Planning with RUSLE*. USDA Agriculture Handbook 703.
    <https://www.ars.usda.gov/ARSUserFiles/64080530/RUSLE/AH_703.pdf>.
15. **R — Verhulst, P.-F. (1838).** “Notice sur la loi que la population suit
    dans son accroissement.” *Correspondance Mathématique et Physique*, 10,
    113–121. Origem do crescimento logístico reservado para recursos
    renováveis; o FK não usa população logística como capacidade automática.

## Mobilidade, migração e transporte

16. **R — Simini, F.; González, M. C.; Maritan, A.; Barabási, A.-L. (2012).**
    “A universal model for mobility and migration patterns.” *Nature*, 484,
    96–100. <https://doi.org/10.1038/nature10856>. Radiation model reservado
    para a substituição da heurística migratória atual.
17. **R — McFadden, D. (1974).** “Conditional Logit Analysis of Qualitative
    Choice Behavior.” Em *Frontiers in Econometrics*, 105–142. Base para
    escolha de destino por utilidade aleatória.
18. **A/R — Hansen, W. G. (1959).** “How Accessibility Shapes Land Use.”
    *Journal of the American Institute of Planners*, 25(2), 73–76.
    <https://doi.org/10.1080/01944365908978307>. Referência conceitual para
    acessibilidade; a função atual de custo é um contrato D próprio.

## Produção, aprendizagem e infraestrutura

19. **R — Cobb, C. W.; Douglas, P. H. (1928).** “A Theory of Production.”
    *American Economic Review*, 18(1), 139–165. Cobb–Douglas permanece
    catalogada, não implementada.
20. **R — Arrow, K. J.; Chenery, H. B.; Minhas, B. S.; Solow, R. M. (1961).**
    “Capital-Labor Substitution and Economic Efficiency.” *Review of Economics
    and Statistics*, 43(3), 225–250. <https://doi.org/10.2307/1927286>. Origem
    da CES reservada.
21. **R — Wright, T. P. (1936).** “Factors Affecting the Cost of Airplanes.”
    *Journal of the Aeronautical Sciences*, 3(4), 122–128.
    <https://doi.org/10.2514/8.155>. Fonte da curva de aprendizagem reservada.
22. **R — Weibull, W. (1951).** “A Statistical Distribution Function of Wide
    Applicability.” *Journal of Applied Mechanics*, 18(3), 293–297.
    <https://doi.org/10.1115/1.4010337>. Reservada para confiabilidade e vida
    útil de infraestrutura.

## Mercado, comércio e distribuição

23. **R — Anderson, J. E.; van Wincoop, E. (2003).** “Gravity with Gravitas: A
    Solution to the Border Puzzle.” *American Economic Review*, 93(1), 170–192.
    <https://doi.org/10.1257/000282803321455214>. Structural gravity reservada;
    o comércio atual é conservação física em rotas declaradas.
24. **A/R — Walras, L. (1874/1877).** *Éléments d’économie politique pure*.
    Origem da tradição de tâtonnement. O ajuste exponencial atual é uma
    adaptação D, não o modelo walrasiano completo.
25. **R — Gini, C. (1912).** *Variabilità e mutabilità*. Base do coeficiente de
    Gini reservado para distribuições materiais futuras.
26. **R — World Bank.** “Gini index — metadata and methodology.”
    <https://data.worldbank.org/indicator/SI.POV.GINI>.
27. **R — UNDP.** *Human Development Report: Technical Notes*.
    <https://hdr.undp.org/data-center/documentation-and-downloads>. Inspiração
    metodológica para indicadores multidimensionais, nunca um escore causal.

## Conhecimento, inovação e difusão

28. **A/R — Bass, F. M. (1969).** “A New Product Growth for Model Consumer
    Durables.” *Management Science*, 15(5), 215–227.
    <https://doi.org/10.1287/mnsc.15.5.215>. A separação entre inovação e
    imitação informa o desenho atual; a equação de Bass integral não foi
    copiada.
29. **A/R — Rogers, E. M. (1962; edições posteriores).** *Diffusion of
    Innovations*. Free Press. Base conceitual para adoção social heterogênea.
30. **R — Henrich, J. et al. (2010).** “Markets, Religion, Community Size, and
    the Evolution of Fairness and Punishment.” *Science*, 327(5972), 1480–1484.
    <https://doi.org/10.1126/science.1182238>. Reservada para investigar, sem
    hardcode, efeitos que o Sentinel possa reconhecer como mercado ou religião.

## Redes, influência e ação coletiva

31. **I — Shannon, C. E. (1948).** “A Mathematical Theory of Communication.”
    *Bell System Technical Journal*, 27, 379–423.
    <https://doi.org/10.1002/j.1538-7305.1948.tb01338.x>. A entropia normalizada
    mede dispersão da influência.
32. **I/A — Freeman, L. C. (1978/1979).** “Centrality in Social Networks:
    Conceptual Clarification.” *Social Networks*, 1(3), 215–239.
    <https://doi.org/10.1016/0378-8733(78)90021-7>. Sustenta a distinção entre
    posição dominante e centralização da distribuição.
33. **I/A — De Cremer, D.; van Dijk, E. (2008/2011).** “Centralized sanctioning
    and legitimate authority promote cooperation in humans.” *Proceedings of
    the Royal Society B*, 278, 2565–2571.
    <https://doi.org/10.1098/rspb.2011.0047>. Sustenta separar coordenação e
    legitimidade de coerção/imposição.
34. **A/R — Ostrom, E. (1990).** *Governing the Commons: The Evolution of
    Institutions for Collective Action*. Cambridge University Press.
    <https://doi.org/10.1017/CBO9780511807763>. Base para participação,
    monitoramento e regras contextuais em ação coletiva.
35. **A/R — Stanish, C. (2017).** *The Evolution of Human Co-operation: Ritual
    and Social Complexity in Stateless Societies*. Cambridge University Press.
    <https://doi.org/10.1017/9781316848128>. Apoia a separação entre ritual,
    cooperação e Estado automático.

## Legitimidade, desigualdade e formação política

36. **I/A — Levi, M.; Sacks, A.; Tyler, T. R. (2009).** “Conceptualizing
    Legitimacy, Measuring Legitimating Beliefs.” *American Behavioral
    Scientist*, 53(3), 354–375.
    <https://doi.org/10.1177/0002764209338797>. Desempenho, competência,
    confiança e justiça procedimental são antecedentes distintos da aceitação.
37. **I/A — Levi, M.; Sacks, A. (2009).** “Legitimating beliefs: Sources and
    indicators.” *Regulation & Governance*, 3(4), 311–333.
    <https://doi.org/10.1111/j.1748-5991.2009.01066.x>.
38. **I/A — Tyler, T. R. (2006).** “Psychological Perspectives on Legitimacy
    and Legitimation.” *Annual Review of Psychology*, 57, 375–400.
    <https://doi.org/10.1146/annurev.psych.57.102904.190038>.
39. **I/A — Lind, E. A.; Kanfer, R.; Earley, P. C. (1990).** “Voice, Control,
    and Procedural Justice.” *Journal of Personality and Social Psychology*,
    59(5), 952–959. <https://doi.org/10.1037/0022-3514.59.5.952>. Apoia tratar
    participação/voz separadamente do resultado material.
40. **A/R — Currie, T. E.; Greenhill, S. J.; Gray, R. D.; Hasegawa, T.; Mace,
    R. (2010).** “Rise and fall of political complexity in island South-East
    Asia and the Pacific.” *Nature*, 467, 801–804.
    <https://doi.org/10.1038/nature09461>. Evidência contra uma progressão
    política obrigatória e irreversível.
41. **A/R — Flannery, K. V. (1999).** “Process and Agency in Early State
    Formation.” *Cambridge Archaeological Journal*, 9(1), 3–21.
    <https://doi.org/10.1017/S0959774300015183>. Apoia mecanismos múltiplos em
    vez de causa única ecológica, ideológica ou pessoal.
42. **A/R — Runciman, W. G. (1982).** “Origins of States: The Case of Archaic
    Greece.” *Comparative Studies in Society and History*, 24(3), 351–377.
    <https://doi.org/10.1017/S0010417500010045>. Apoia múltiplas trajetórias e
    a necessidade de permanência antes de reconhecer um Estado.
43. **R — Besley, T.; Persson, T. (2009).** “The Origins of State Capacity:
    Property Rights, Taxation, and Politics.” *American Economic Review*,
    99(4), 1218–1244. <https://doi.org/10.1257/aer.99.4.1218>. Reservada para
    capacidade fiscal e legal explícitas.
44. **A/R — Boranbay, S.; Guerriero, C. (2020).** “The Origins of the State:
    Technology, Cooperation and Institutions.” *Journal of Institutional
    Economics*, 17(1), 29–51.
    <https://doi.org/10.1017/S1744137420000569>. Útil como hipótese comparativa
    para cooperação, compromisso e bens públicos na Mesopotâmia, não como lei.
45. **A/R — van Bavel, B.; Scheffer, M. (2021).** “Historical effects of shocks
    on inequality: the great leveler revisited.” *Humanities and Social Sciences
    Communications*, 8, 76. <https://doi.org/10.1057/s41599-021-00763-4>.
    Mostra que choques semelhantes produzem efeitos distributivos diferentes
    conforme poder e instituições.
46. **R — Alfani, G.; Bolla, M.; Scheidel, W. (2025).** “A comparison of income
    inequality in the Roman and Chinese Han empires.” *Nature Communications*,
    16, 3248. <https://doi.org/10.1038/s41467-025-58581-0>. Referência futura
    para desigualdade e extração em impérios; posterior ao período inicial do
    projeto e ainda não usada como calibração.

## Base histórica do World Pack Babylonia-Inspired

47. **H — Charpin, D.** “La politique hydraulique des rois
    paléo-babyloniens.”
    <https://www.cambridge.org/core/services/aop-cambridge-core/content/view/894755C5A9CCC379418E27B88566CA03/S0395264900034569a.pdf/la-politique-hydraulique-des-rois-paleo-babyloniens.pdf>.
48. **H — Joannès, F.** “Les droits sur l’eau en Babylonie récente.”
    <https://www.cambridge.org/core/journals/annales-histoire-sciences-sociales/article/les-droits-surleau-en-babylonie-recente/02B10D108B55270032835E9F3A7F3B97>.
49. **H — Jursa, M.** “Cuneiform Writing in Neo-Babylonian Temple
    Communities.”
    <https://academic.oup.com/edited-volume/27992/chapter-abstract/211698375>.
50. **H — Waerzeggers, C.** “The Pious King: Royal Patronage of Temples.”
    <https://academic.oup.com/edited-volume/27992/chapter-abstract/211713903>.
51. **H — *The City of Babylon*, capítulo “Land and Peoples”.**
    <https://www.cambridge.org/core/books/abs/city-of-babylon/land-and-peoples/CF620E7DF0F8F20D4EED6CB9376D3F10>.
52. **H — Lawrence, D. et al.** “Hubs and upstarts: pathways to urbanism in the
    northern Fertile Crescent.” *Antiquity*.
    <https://www.cambridge.org/core/journals/antiquity/article/hubs-and-upstarts-pathways-to-urbanism-in-the-northern-fertile-crescent/C6EF072AF89E57B79532EB1551CA7EE5>.

## Guerra, coerção e conflito — reservadas

53. **R — Lanchester, F. W. (1916).** *Aircraft in Warfare: The Dawn of the
    Fourth Arm*. Origem dos modelos de atrição; sua aplicação depende do tipo
    de combate e não está no motor.
54. **R — Turchin, P.; Nefedov, S. A. (2009).** *Secular Cycles*. Princeton
    University Press. Referência para hipóteses de dinâmica estrutural e
   instabilidade; não é uma equação implementada nem previsão adotada.

## Descontentamento, mobilização e cisão — fronteira futura

55. **A/R — Granovetter, M. (1978).** “Threshold Models of Collective
    Behavior.” *American Journal of Sociology*, 83(6), 1420–1443.
    <https://doi.org/10.1086/226707>. Apoia distribuições heterogêneas de
    limiares; não autoriza um limiar universal de rebelião.
56. **A/R — Kuran, T. (1989).** “Sparks and Prairie Fires: A Theory of
    Unanticipated Political Revolution.” *Public Choice*, 61, 41–74.
    <https://doi.org/10.1007/BF00116762>. Base para separar preferência privada,
    oposição expressa e cascatas de participação.
57. **A/R — Wimmer, A.; Cederman, L.-E.; Min, B. (2009).** “Ethnic Politics
    and Armed Conflict: A Configurational Analysis of a New Global Data Set.”
    *American Sociological Review*, 74(2), 316–337.
    <https://doi.org/10.1177/000312240907400208>. A diversidade em si não é o
    mecanismo; exclusão e configuração política importam.
58. **A/R — Cederman, L.-E.; Wimmer, A.; Min, B. (2010).** “Why Do Ethnic
    Groups Rebel? New Data and Analysis.” *World Politics*, 62(1), 87–119.
    <https://doi.org/10.1017/S0043887109990219>. Reservada para exclusão,
    capacidade e mobilização, sem transformar identidade em destino político.
59. **A/R — Gleditsch, K. S.; Ruggeri, A. (2010).** “Political Opportunity
    Structures, Democracy, and Civil War.” *Journal of Peace Research*, 47(3),
    299–310. <https://doi.org/10.1177/0022343310362293>. Apoia distinguir agravo
    de oportunidade e capacidade para ação organizada.
60. **A/R — Regan, P. M.; Norton, D. (2005).** “Greed, Grievance, and
    Mobilization in Civil Wars.” *Journal of Conflict Resolution*, 49(3),
    319–336. <https://doi.org/10.1177/0022002704273441>. Reforça que mobilização
    é mecanismo intermediário, não consequência automática do agravo.
61. **A/R — McAdam, D. (1986).** “Recruitment to High-Risk Activism: The Case
    of Freedom Summer.” *American Journal of Sociology*, 92(1), 64–90.
    <https://doi.org/10.1086/228463>. Sustenta separar disposição individual de
    recrutamento por vínculos, experiência e afiliação organizacional.
62. **A/R — McAdam, D.; Paulsen, R. (1993).** “Specifying the Relationship
    Between Social Ties and Activism.” *American Journal of Sociology*, 99(3),
    640–667. <https://doi.org/10.1086/230319>. Apoia relações múltiplas e
    pressões conflitantes em vez de uma contagem indiferenciada de vínculos.
63. **A/R — Gould, R. V. (1991).** “Multiple Networks and Mobilization in the
    Paris Commune, 1871.” *American Sociological Review*, 56(6), 716–729.
    <https://doi.org/10.2307/2096251>. Evidência histórica de interação entre
    redes organizacionais e informais na mobilização.
64. **A/R — Chwe, M. S.-Y. (1999).** “Structure and Strategy in Collective
    Action.” *American Journal of Sociology*, 105(1), 128–156.
    <https://doi.org/10.1086/210269>. Mostra que limiares dependem da estrutura
    de comunicação e da estratégia, não apenas de preferências agregadas.

## Redes multigrupo e coalizões — fronteira futura

65. **A/R — Cartwright, D.; Harary, F. (1956).** “Structural Balance: A
    Generalization of Heider's Theory.” *Psychological Review*, 63(5), 277–293.
    <https://doi.org/10.1037/h0046049>. Base matemática para redes assinadas;
    não implica que toda rede real alcance equilíbrio estrutural.
66. **A/R — Szell, M.; Lambiotte, R.; Thurner, S. (2010).** “Multirelational
    Organization of Large-scale Social Networks in an Online World.” *PNAS*,
    107(31), 13636–13641. <https://doi.org/10.1073/pnas.1004008107>. Evidência
    empírica de camadas positivas e negativas com topologias, reciprocidades e
    papéis diferentes; seu domínio moderno não calibra sociedades antigas.
67. **A/R — Kivelä, M. et al. (2014).** “Multilayer Networks.” *Journal of
    Complex Networks*, 2(3), 203–271.
    <https://doi.org/10.1093/comnet/cnu016>. Formalismo geral reservado para
    representar domínios relacionais sem colapsá-los em uma única aresta.
68. **A/R — Caplow, T. (1956).** “A Theory of Coalitions in the Triad.”
    *American Sociological Review*, 21(4), 489–493.
    <https://doi.org/10.2307/2088718>. Apoia tratar poder relativo e alternativas
    de coalizão como estado multilateral, não média de afinidades pareadas.
69. **A/R — Riedl, A.; Okada, A. (2005).** “Inefficiency and Social Exclusion
    in a Coalition Formation Game: Experimental Evidence.” *Games and Economic
    Behavior*, 50(2), 278–311.
    <https://doi.org/10.1016/j.geb.2004.02.006>. Reservada para barganha,
    reciprocidade e exclusão na formação de coalizões; não fornece parâmetros
    históricos diretamente transferíveis.

## Autoridade estatal, poder e implementação — fronteira futura

70. **A/R — Dahl, R. A. (1957).** “The Concept of Power.” *Behavioral
    Science*, 2(3), 201–215. <https://doi.org/10.1002/bs.3830020303>. Sustenta
    poder como relação causal comparável, não atributo absoluto de um governante.
71. **A/R — Bachrach, P.; Baratz, M. S. (1962).** “Two Faces of Power.”
    *American Political Science Review*, 56(4), 947–952.
    <https://doi.org/10.2307/1952796>. Apoia observar controle de agenda e
    não-decisões além das decisões visíveis.
72. **A/R — Shapley, L. S.; Shubik, M. (1954).** “A Method for Evaluating the
    Distribution of Power in a Committee System.” *American Political Science
    Review*, 48(3), 787–792. <https://doi.org/10.2307/1951053>. Reserva índices
    de poder pivotal apenas para regras de decisão explícitas; peso nominal não
    equivale automaticamente a poder.
73. **A/R — Tsebelis, G. (1995).** “Decision Making in Political Systems: Veto
    Players in Presidentialism, Parliamentarism, Multicameralism and
    Multipartyism.” *British Journal of Political Science*, 25(3), 289–325.
    <https://doi.org/10.1017/S0007123400007225>. Base para veto e estabilidade
    decisória sem presumir igualdade de influência.
74. **A/R — Acemoglu, D.; Robinson, J. A. (2006).** “De Facto Political Power
    and Institutional Persistence.” *American Economic Review*, 96(2), 325–330.
    <https://doi.org/10.1257/000282806777212549>. Sustenta separar autoridade
    institucional de poder político baseado em recursos e organização.
75. **A/R — Mann, M. (1984).** “The Autonomous Power of the State: Its Origins,
    Mechanisms and Results.” *European Journal of Sociology*, 25(2), 185–213.
    <https://doi.org/10.1017/S0003975600004239>. Base para distinguir decisão
    autônoma da capacidade infraestrutural de executar decisões no território.
76. **A/R — Besley, T.; Persson, T. (2009).** “The Origins of State Capacity:
    Property Rights, Taxation, and Politics.” *American Economic Review*, 99(4),
    1218–1244. <https://doi.org/10.1257/aer.99.4.1218>. Reserva capacidades
    fiscal e legal como estoques construídos, não poderes instantâneos do grupo
    governante.

## Transformação da paisagem e produtividade — fronteira futura

77. **A/R — van Ittersum, M. K. et al. (2013).** “Yield Gap Analysis with
    Local to Global Relevance—A Review.” *Field Crops Research*, 143, 4–17.
    <https://doi.org/10.1016/j.fcr.2012.09.009>. Base para separar rendimento
    potencial, limitado por água e efetivamente realizado, sem bônus universal.
78. **A/R — Maas, E. V.; Hoffman, G. J. (1977).** “Crop Salt
    Tolerance—Current Assessment.” *Journal of the Irrigation and Drainage
    Division*, 103(2), 115–134.
    <https://doi.org/10.1061/JRCEA4.0001137>. Reserva respostas à salinidade
    específicas por cultura e ambiente.
79. **H/A — Jacobsen, T.; Adams, R. M. (1958).** “Salt and Silt in Ancient
    Mesopotamian Agriculture.” *Science*, 128(3334), 1251–1258.
    <https://doi.org/10.1126/science.128.3334.1251>. Base histórica para tratar
    irrigação, drenagem, sedimento e sal como dinâmica acoplada; não calibra
    sozinho uma trajetória do fixture.
80. **A/R — Altaweel, M.; Watanabe, C. E. (2012).** “Assessing the Resilience
    of Irrigation Agriculture: Applying a Social–Ecological Model for
    Understanding the Mitigation of Salinization.” *Journal of Archaeological
    Science*, 39(4), 1160–1171.
    <https://doi.org/10.1016/j.jas.2011.12.020>. Sustenta manutenção, drenagem,
    lixiviação e pousio como respostas condicionais em contexto mesopotâmico.
81. **R — Neumann, K. et al. (2010).** “The Yield Gap of Global Grain
    Production: A Spatial Analysis.” *Agricultural Systems*, 103(5), 316–326.
    <https://doi.org/10.1016/j.agsy.2010.02.004>. Evidência de heterogeneidade
    espacial e associação com irrigação, acesso, trabalho, mercado e declive;
    dados modernos não fornecem multiplicadores antigos.

## Envelope geofísico e acesso material

82. **A/R — FAO AQUASTAT (2019).** “Internal Renewable Water Resources.”
    <https://www.fao.org/faoterm/viewentry/en/?entryId=100400>. Define recursos
    renováveis internos por fluxos fluviais e recarga de aquíferos gerados por
    precipitação, evitando dupla contagem de águas superficial e subterrânea.
83. **A/R — Elimelech, M.; Phillip, W. A. (2011).** “The Future of Seawater
    Desalination: Energy, Technology, and the Environment.” *Science*,
    333(6043), 712–717. <https://doi.org/10.1126/science.1200488>. Sustenta que
    dessalinização transforma uma fonte mediante energia, infraestrutura e
    impactos ambientais; não torna água doce um recurso sem custo.
84. **H/A — Diederich, J. L. et al. (2020).** “A 68 ka Precipitation Record
    from the Hyperarid Core of the Atacama Desert in Northern Chile.” *Global
    and Planetary Change*, 184, 103054.
    <https://doi.org/10.1016/j.gloplacha.2019.103054>. Base para preservar
    hiper-aridez e heterogeneidade de precipitação como condições geofísicas,
    não como parâmetros anuláveis por tecnologia.

## Escala espacial, percolação e validação por checkpoints — arquitetural

82a. **A — Broadbent, S. R.; Hammersley, J. M. (1957).** “Percolation processes. I. Crystals and mazes.” *Proceedings of the Cambridge Philosophical Society*, 53(3), 629–641. <https://doi.org/10.1017/S0305004100032680>. Define o modelo de percolação em grafo como propagação por arestas com probabilidade — base para analogia `D→F→A` via `E_t` sem afirmar equivalência a *invasion percolation* clássica.
82b. **A — Stauffer, D.; Aharony, A. (1994).** *Introduction to Percolation Theory*. 2nd ed. Taylor & Francis. <https://doi.org/10.1201/9781315274386>. Sistematiza `p_c`, cluster e escala, sustentando que custo deve seguir `|A|+|F|` e não `|V|`.
82c. **A — Isichenko, M. B. (1992).** “Percolation, statistical topography, and transport in random media.” *Reviews of Modern Physics*, 64(4), 961–988. <https://doi.org/10.1103/RevModPhys.64.961>. Sustenta percolação como estrutura de propagação dinâmica, não como dinâmica histórica completa do FK.
82d. **A — Grimmett, G. (1999).** *Percolation*. 2nd ed. Springer. <https://doi.org/10.1007/978-3-662-03981-6>. Sustenta tratamento rigoroso de fronteira e conectividade, sem introduzir roteiro histórico no motor.
82e. **A — FK, M14 — Checkpoints como observação (2026).** `FK_CAUSAL_SPATIAL_SCALE_PERCOLATION_BATCH_VALIDATION.md` e `FK_SPATIAL_SCALE_ACTIVE_CELLS_AND_VALIDATION_CHECKPOINTS.md` (docs internos, 2026-08-10). Definem que `5000` ticks com 50 checkpoints custam `5000` transições, não `127500`, e que validação deve usar distribuição de batch `B(θ)` e `S∈{STRONG,PARTIAL,NO_MATCH}`.

## Excedente, capital, especialização e memória individual

85. **I/A — Solow, R. M. (1956).** “A Contribution to the Theory of Economic
    Growth.” *Quarterly Journal of Economics*, 70(1), 65–94.
    <https://doi.org/10.2307/1884513>. Referência para acumulação com
    depreciação e retornos decrescentes; não calibra economias antigas.
86. **A/R — Testart, A. et al. (1982).** “The Significance of Food Storage
    Among Hunter-Gatherers: Residence Patterns, Population Densities, and
    Social Inequalities.” *Current Anthropology*, 23(5), 523–537.
    <https://doi.org/10.1086/202894>. Sustenta separar produção, acumulação e
    consequências distributivas, sem tornar armazenamento causa única.
87. **H/A — Kuijt, I.; Finlayson, B. (2009).** “Evidence for Food Storage and
    Predomestication Granaries 11,000 Years Ago in the Jordan Valley.” *PNAS*,
    106(27), 10966–10970. <https://doi.org/10.1073/pnas.0812764106>.
88. **A/R — Merton, R. K. (1968).** “The Matthew Effect in Science.”
    *Science*, 159(3810), 56–63.
    <https://doi.org/10.1126/science.159.3810.56>. Base para separar impacto,
    reconhecimento e vantagem cumulativa.
89. **A/R — Bol, T.; de Vaan, M.; van de Rijt, A. (2018).** “The Matthew
    Effect in Science Funding.” *PNAS*, 115(19), 4887–4890.
    <https://doi.org/10.1073/pnas.1719557115>. Evidência causal moderna de
    reconhecimento inicial alterando acesso posterior a recursos; não fornece
    parâmetros históricos.
90. **A/R — Liu, X. et al. (2015).** “Modeling Knowledge Diffusion in
    Scientific Innovation Networks.” *Scientometrics*, 105, 1953–1984.
    <https://doi.org/10.1007/s11192-015-1761-9>. Apoia posição de rede e
    recombinação como mecanismos distintos de uma habilidade individual fixa.

## Curso de vida, trabalho, sexo e gênero — fronteira futura

91. **I/A — Koster, J. M. et al. (2020).** “The Life History of Human
    Foraging: Cross-Cultural and Individual Variation.” *Science Advances*,
    6(26), eaax9070. <https://doi.org/10.1126/sciadv.aax9070>. Cerca de 23 mil
    registros de caça de mais de 1.800 pessoas em 40 locais mostram pico médio
    entre 30 e 35 anos, manutenção de habilidade por boa parte da vida adulta e
    grande heterogeneidade individual e local; sustenta curvas de tarefa, não
    uma faixa ativa universal.
92. **I/A — Gurven, M.; Kaplan, H.; Gutierrez, M. (2006).** “How Long Does It
    Take to Become a Proficient Hunter? Implications for the Evolution of
    Extended Development and Long Life Span.” *Journal of Human Evolution*,
    51(5), 454–470. <https://doi.org/10.1016/j.jhevol.2006.05.003>. Distingue
    maturidade corporal de competência aprendida e impede usar idade ou força
    como proxy único de produtividade.
93. **I/A — Lew-Levy, S. et al. (2022).** “Socioecology Shapes Child and
    Adolescent Time Allocation in Twelve Hunter-Gatherer and Mixed-Subsistence
    Forager Societies.” *Scientific Reports*, 12, 8054.
    <https://doi.org/10.1038/s41598-022-12217-1>. Base comparativa de 690 jovens
    de 3–18 anos para cuidado, produção de alimento, trabalho doméstico e
    brincadeira; evidencia variação ecológica e cultural da contribuição jovem.
94. **I/A — Froehle, A. W. et al. (2019).** “Physical Activity and Time
    Budgets of Hadza Forager Children: Implications for Self-Provisioning and
    the Ontogeny of the Sexual Division of Labor.” *American Journal of Human
    Biology*, 31(1), e23209. <https://doi.org/10.1002/ajhb.23209>. Quantifica
    mudanças por idade, sexo, atividade dentro/fora do acampamento e retorno
    energético; não é perfil transferível automaticamente a agricultores.
95. **I/A — Gurven, M.; Jaeggi, A. V.; Kaplan, H.; Cummings, D. (2013).**
    “Physical Activity and Modernization among Bolivian Amerindians.” *PLOS
    ONE*, 8(1), e55679. <https://doi.org/10.1371/journal.pone.0055679>. Registra
    orçamento de atividades Tsimane por idade, sexo, estação, produção direta,
    cuidado e processamento doméstico, mostrando que atividade e tipo de tarefa
    mudam ao longo da vida.
96. **I/A — Codding, B. F.; Bliege Bird, R.; Bird, D. W. (2011).**
    “Provisioning Offspring and Others: Risk–Energy Trade-offs and Gender
    Differences in Hunter–Gatherer Foraging Strategies.” *Proceedings of the
    Royal Society B*, 278(1717), 2502–2509.
    <https://doi.org/10.1098/rspb.2010.2403>. Apoia representar cuidado,
    cooperação, risco e retorno energético como mecanismos de escolha de tarefa,
    não como incapacidade fixa de um gênero.
97. **A/R — Anderson, A. et al. (2023; correção 2024).** “The Myth of Man the
    Hunter: Women’s Contribution to the Hunt across Ethnographic Contexts.”
    *PLOS ONE*, 18(6), e0287101.
    <https://doi.org/10.1371/journal.pone.0287101>; correção metodológica:
    <https://doi.org/10.1371/journal.pone.0309543>. Evidência e controvérsia
    metodológica reforçam que o motor não pode codificar “homem caça/mulher
    coleta” como lei universal.
98. **A/R — Humphries, J.; Sarasúa, C. (2012).** “Off the Record: Reconstructing
    Women’s Labor Force Participation in the European Past.” *Feminist
    Economics*, 18(4), 39–67.
    <https://doi.org/10.1080/13545701.2012.746465>. Reserva metodológica para
    sub-registro histórico de trabalho feminino, familiar, informal e doméstico;
    ausência documental não equivale a inatividade.
99. **I/A — Humphries, J. (2010).** *Childhood and Child Labour in the British
    Industrial Revolution*. Cambridge University Press.
    <https://doi.org/10.1017/CBO9780511780455>. Combina análise quantitativa e
    qualitativa de mais de 600 autobiografias operárias para estimar idade de
    início, ocupações, aprendizagem e escolarização. Sustenta perfis históricos
    de trabalho infantil dependentes de família, setor, tecnologia e período,
    não uma participação infantil fixa ou universal.

## Extremos, risco e encadeamentos

100. **A/R — UNDRR (2017).** “Exposure.” *Sendai Framework Terminology on
     Disaster Risk Reduction*. <https://www.undrr.org/terminology/exposure>.
     Define exposição como pessoas, infraestrutura e capacidades produtivas em
     áreas sujeitas a hazard e exige combiná-la com vulnerabilidade e capacidade
     para estimar risco. Sustenta ADR 0037; não fornece coeficientes antigos.
101. **A/R — IPCC (2022).** “Point of Departure and Key Concepts.” Em *Climate
     Change 2022: Impacts, Adaptation and Vulnerability*, AR6 WGII, cap. 1.
     <https://www.ipcc.ch/report/ar6/wg2/chapter/chapter-1/>. Sustenta risco como
     interação dinâmica entre hazard, exposição e vulnerabilidade e distingue
     riscos compostos, em cascata e agregados. O FK usa somente essa estrutura.
102. **A/R — Murnane, R. et al. (2019).** “Extensible Data Schemas for
     Multiple Hazards, Exposure and Vulnerability Data.” UNDRR.
     <https://www.undrr.org/publication/extensible-data-schemas-multiple-hazards-exposure-and-vulnerability-data>.
     Sustenta manter hazard, exposição e vulnerabilidade como superfícies de
     estado separadas em modelos multihazard; não calibra os priors Classe D.

## Erosão e recuperação da paisagem

103. **A/R — FAO Global Soil Partnership.** “Soil erosion: drivers and
     impacts.” <https://www.fao.org/global-soil-partnership/areas-of-work/soil-erosion/en/>.
     Distingue erosão natural de sua aceleração por uso humano, registra que a
     perda pode superar muito a formação de solo e lista cobertura, cultivo
     reduzido e terraços como prevenção. Sustenta não recriar topsoil por uma
     taxa genérica de recuperação.
104. **A/R — FAO.** “Soil degradation/restoration.”
     <https://www.fao.org/soils-portal/soil-degradation-restoration/en/>.
     Distingue prevenção, mitigação e reabilitação; esta última tende a exigir
     investimento mais longo e caro quando a degradação é severa. Sustenta
     separar recuperação passiva, controle do dano e intervenção ativa.
105. **A/R — FAO.** “What is Conservation Agriculture?”
     <https://www.fao.org/conservation-agriculture/overview/what-is-conservation-agriculture/en/>.
     Identifica perturbação mínima, cobertura permanente e diversificação como
     mecanismos que favorecem processos biológicos e regeneração; as práticas
     precisam ser adaptadas localmente e não fornecem um coeficiente universal.
106. **A — Yang, R. et al. (2023).** “Effect of vegetation restoration on soil
     erosion control and soil carbon and nitrogen dynamics: A meta-analysis.”
     *Soil & Tillage Research*, 228, 105611.
     <https://doi.org/10.1016/j.still.2023.105611>. Síntese de 88 estudos mostra
     redução de runoff/perda de solo e recuperação heterogênea de carbono e
     nitrogênio segundo vegetação, profundidade, textura, clima e posição na
     encosta; sustenta curvas condicionais e múltiplos estoques.

## Provisão urbana, especialização e dependência comercial

107. **A — Gaastra, J. S.; Lawrence, D.; Tumolo, V. (2024).** “Provisioning
     urbanism: a comparative urban-rural zooarchaeology of ancient Southwest
     Asia.” *Antiquity*, 98(398). <https://doi.org/10.15184/aqy.2024.24>.
     Comparação entre seis regiões, três classes de uso da terra e cinco
     milênios encontra provisão animal rural–urbana sistemática. Centros podiam
     atender demanda além da paisagem imediata por múltiplas fontes, embora
     alguns padrões pressionassem produtores rurais e fossem insustentáveis.
108. **I/A — Kennedy, H. (2011).** “The Feeding of the Five Hundred Thousand:
     Cities and Agriculture in Early Islamic Mesopotamia.” *Iraq*, 73, 177–199.
     <https://doi.org/10.1017/S0021088900000152>. Relaciona produtividade
     agrícola, transporte fluvial, estrutura fiscal, demanda urbana e
     investimento hidroagrícola; sustenta representar esses mecanismos
     separadamente em vez de um bônus comercial.
109. **I/A — Hohlfelder, R. L.; Vann, R. L. (2000).** “Cabotage at Aperlae in
     ancient Lycia.” *International Journal of Nautical Archaeology*, 29(1),
     126–135. <https://doi.org/10.1006/ijna.2000.0281>. Caso arqueológico de
     assentamento com hinterland restritivo que exportava produto especializado
     e obtinha necessidades por rede costeira; apoia troca condicionada a rota
     e produto, não independência do ambiente.
110. **A/R — Chatzimichali, A. (2021).** “Managing food storage in the Roman
     Empire.” *Quaternary International*, 597, 63–75.
     <https://doi.org/10.1016/j.quaint.2020.08.007>. Mostra que provisão urbana
     extensa exigiu estradas/rotas, armazéns, recipientes, processamento e
     controle de temperatura/umidade; importação depende de capital físico e
     preservação, não apenas existência abstrata de comércio.
111. **I/A — Wright, H. T.; Johnson, G. A. (1975).** “Population, Exchange,
     and Early State Formation in Southwestern Iran.” *American
     Anthropologist*, 77(2), 267–289.
     <https://doi.org/10.1525/aa.1975.77.2.02a00020>. Base comparativa para
     redes de assentamento, circulação e formação política; não autoriza uma
     direção causal universal entre comércio, urbanização e Estado.
112. **A/R — Hammer, E.; Stone, E. C.; Jotheri, J.; Altaweel, M.; Zaina, F.
     et al. (2023).** “The Suburbs of the Early Mesopotamian City of Ur
     (Tell al-Muqayyar, Iraq).” *American Journal of Archaeology*, 127(4),
     459–488. <https://doi.org/10.1086/725907>. Documenta que bordas, subúrbios
     e ocupação extramural alteram a área observada; fornece comparação de ordem
     de grandeza para Uruk, sem calibrar a curva de área do FK.
113. **A/R — Smith, M. E.; Lobo, J.; Peeples, M. A.; York, A. M.; Stanley,
     B. W. et al. (2021).** “The persistence of ancient settlements and urban
     sustainability.” *PNAS*, 118(20), e2018155118.
     <https://doi.org/10.1073/pnas.2018155118>. Separa persistência de ocupação,
     escala demográfica, instituições e práticas culturais; apoia memória
     temporal multidimensional, não os coeficientes D atuais.
114. **A/R — Mills, B. J.; Clark, J. J.; Peeples, M. A.; Haas, W. R. Jr. et al.
     (2013).** “Transformation of social networks in the late pre-Hispanic US
     Southwest.” *PNAS*, 110(15), 5785–5790.
     <https://doi.org/10.1073/pnas.1219966110>. Demonstra análise arqueológica
     de centralidade e mudança de redes, preservando a distinção entre distância
     espacial e conectividade social.
115. **R — Jedwab, R.; Johnson, N. D.; Koyama, M. (2022).** “Medieval cities
     through the lens of urban economics.” *Regional Science and Urban
     Economics*, 94, 103598.
     <https://doi.org/10.1016/j.regsciurbeco.2020.103598>. Sintetiza excedente,
     geografia, aglomeração e capital humano junto de doença, conflito e
     barreiras à mobilidade; apoia canais separados, não pesos universais.
116. **A/R — Klassen, S.; Carter, A. K.; Evans, D. H. et al. (2021).** “The
     evolution of agro-urbanism: A case study from Angkor, Cambodia.” *Journal
     of Anthropological Archaeology*, 63, 101323.
     <https://doi.org/10.1016/j.jaa.2021.101323>. Mostra crescimento distinto do
     núcleo e da metrópole e participação conjunta de infraestrutura dirigida e
     organização local.
117. **R — Barthel, S.; Isendahl, C. (2013).** “Urban gardens, agriculture,
     and water management: Sources of resilience for long-term food security in
     cities.” *Ecological Economics*, 86, 224–234.
     <https://doi.org/10.1016/j.ecolecon.2012.06.018>. Apoia separar produção
     próxima, infraestrutura hídrica, provisão por rede e vulnerabilidade a
     interrupções de abastecimento.
118. **A — Page, S. E. (1999).** “On the Emergence of Cities.” *Journal of
     Urban Economics*, 45(1), 184–208.
     <https://doi.org/10.1006/juec.1998.2091>. Modela formação endógena de
     cidades a partir da distribuição populacional, atratividade e distância,
     mostrando múltiplos resultados e sensibilidade às condições iniciais;
     apoia tempo de evento e dependência de trajetória, não os priors D.
119. **A — Bosker, M.; Buringh, E. (2017).** “City seeds: Geography and the
     origins of the European city system.” *Journal of Urban Economics*, 98,
     139–157. <https://doi.org/10.1016/j.jue.2015.09.003>. A comparação de
     cidades e mais de 250 mil locais potenciais encontra papel dominante da
     geografia física nas chances urbanas; sustenta manter terra e acesso
     material dentro da evidência, sem transportar coeficientes europeus.
120. **A — Ortman, S. G.; Coffey, G. D. (2017).** “Settlement Scaling in
     Middle-Range Societies.” *American Antiquity*, 82(4), 662–682.
     <https://doi.org/10.1017/aaq.2017.42>. Encontra relações de escala em
     assentamentos arqueológicos e fundamenta o equilíbrio contínuo entre
     benefícios da interação e custos de movimento.
121. **A — Hirth, K. G. (1978).** “Interregional Trade and the Formation of
     Prehistoric Gateway Communities.” *American Antiquity*, 43(1), 35–45.
     <https://doi.org/10.2307/279629>. Relaciona centros de passagem a posições
     estratégicas em rotas e circulação de bens; apoia centralidade de rede
     como mecanismo adicional, nunca como definição universal de cidade.

122. **I/A — Kelly, R. L. (1992).** “Mobility/Sedentism: Concepts,
     Archaeological Measures, and Effects.” *Annual Review of Anthropology*,
     21, 43–66. <https://doi.org/10.1146/annurev.an.21.100192.000355>.
     Sustenta tratar mobilidade e sedentarismo como dimensões e medidas, não
     como dois tipos naturais separados por população.
123. **A — Binford, L. R. (1980).** “Willow Smoke and Dogs' Tails:
     Hunter-Gatherer Settlement Systems and Archaeological Site Formation.”
     *American Antiquity*, 45(1), 4–20. <https://doi.org/10.2307/279653>.
     Fundamenta separar mobilidade residencial de deslocamentos logísticos e
     relacionar organização do assentamento à distribuição de recursos.
124. **I/A — Kent, S. (1992).** “Studying Variability in the Archaeological
     Record: An Ethnoarchaeological Model for Distinguishing Mobility
     Patterns.” *American Antiquity*, 57(4), 635–660.
     <https://doi.org/10.1017/S0002731600054779>. Sustenta combinar duração,
     tamanho do sítio, armazenamento, inventários e arquitetura, sem usar um
     indicador isolado como definição de permanência.
125. **A — Grove, M. et al. (2023).** “Moving far or moving often? A neglected
     axis of variation in hunter-gatherer mobility.” *Journal of Archaeological
     Science: Reports*, 52, 104266.
     <https://doi.org/10.1016/j.jasrep.2023.104266>. Demonstra que frequência e
     distância de movimento são eixos ortogonais; fica reservada para a
     resolução dinâmica de mobilidade além do fluxo intercelular anual.
126. **I/A — Haas, W. R. et al. (2019).** “Dukha Mobility in a Constructed
     Environment: Past Camp Use Predicts Future Use in the Mongolian Taiga.”
     *American Antiquity*, 84(2), 215–233.
     <https://doi.org/10.1017/aaq.2018.88>. Apoia memória de recorrência e
     vínculo construído mesmo em sociedades móveis; não calibra `rho`.
127. **A/R — Frachetti, M. D. (2012).** “Multiregional Emergence of Mobile
     Pastoralism and Nonuniform Institutional Complexity across Eurasia.”
     *Current Anthropology*, 53(1), 2–38. <https://doi.org/10.1086/663692>.
     Sustenta que mobilidade e alinhamentos institucionais complexos podem
     coexistir e seguir trajetórias regionais não uniformes.
128. **A/R — Honeychurch, W. (2014).** “Alternative Complexities: The
     Archaeology of Pastoral Nomadic States.” *Journal of Archaeological
     Research*, 22, 277–326. <https://doi.org/10.1007/s10814-014-9073-9>.
     Fundamenta uma camada política não dependente de cidades ou sedentarismo.

129. **A/R — Ayers, R. S.; Westcot, D. W. (1985).** *Water Quality for
     Agriculture*. FAO Irrigation and Drainage Paper 29 Rev. 1.
     <https://www.fao.org/4/t0234e/t0234e00.htm>. Base para balanço de sal,
     lixiviação, lençol freático raso, retorno capilar e qualidade da água.
130. **A/R — FAO (2001).** *Drainage of Irrigated Lands*.
     <https://www.fao.org/4/ai587e/ai587e.pdf>. Base operacional para recarga,
     elevação do lençol, waterlogging, descarga, manutenção e destino da água.
131. **A/R — Steduto, P. et al. (2012).** *Crop Yield Response to Water*.
     FAO Irrigation and Drainage Paper 66.
     <https://www.fao.org/4/i2800e/i2800e00.htm>. Sustenta separar estresse de
     aeração do déficit hídrico e explicita a escassez de parâmetros definitivos.

132. **A/R — USDA Natural Resources Conservation Service.** “Water Erosion
     (RUSLE2).” <https://www.nrcs.usda.gov/resources/tech-tools/water-erosion-rusle2>.
     Documentação oficial do modelo empírico/processual de erosão laminar e em
     sulcos por chuva e runoff; sustenta manter erosividade, erodibilidade,
     declive, cobertura e práticas como fatores separados e respeitar o domínio.
133. **A/R — USDA Agricultural Research Service.** *RUSLE2 Science
     Documentation*.
     <https://www.ars.usda.gov/ARSUserFiles/60600505/RUSLE/RUSLE2_Science_Doc.pdf>.
     Explicita a integração temporal de erosividade e cover-management e as
     equações usadas para erosão, deposição e carga de sedimento.
134. **A — Corbin, J. D. et al. (2020).** “A meta-analysis contrasting active
     versus passive restoration practices in dryland agricultural ecosystems.”
     *PeerJ*, 8, e10428. <https://doi.org/10.7717/peerj.10428>. Demonstra que o
     resultado depende do tipo de intervenção, indicador e contexto de terras
     secas; sustenta vias passiva e ativa independentes, sem superioridade fixa.
135. **A/R — Eurostat (2018).** *Economy-wide Material Flow Accounts
     Handbook*. <https://ec.europa.eu/eurostat/web/environment/methodology>.
     Distingue extração doméstica, importação/exportação física, uso, outputs
     processados, resíduos e itens de balanço. Sustenta separar ocorrência
     geofísica, inventário econômico e fluxos de transformação.
136. **A/R — Eurostat.** “ESA supply, use and input-output tables —
     Methodology.”
     <https://ec.europa.eu/eurostat/web/esa-supply-use-input-tables/methodology>.
     Estabelece identidades por produto entre oferta e usos intermediários,
     finais, formação de capital e exportações; base contábil da M12.5a.
137. **R — Leontief, W. W. (1936).** “Quantitative Input and Output Relations
     in the Economic System of the United States.” *Review of Economic
     Statistics*, 18(3), 105–125. <https://doi.org/10.2307/1927837>.
     Origem da representação matricial de coeficientes técnicos entre insumos
     e produtos; não fornece coeficientes transportáveis ao mundo antigo.
138. **A — Schlager, E.; Ostrom, E. (1992).** “Property-Rights Regimes and
     Natural Resources: A Conceptual Analysis.” *Land Economics*, 68(3),
     249–262. <https://www.jstor.org/stable/3146375>. Distingue acesso,
     retirada, manejo, exclusão e alienação, sustentando a separação entre
     benefício operacional, controle e transferibilidade na ADR 0057.
139. **A/R — United Nations Statistics Division.** *System of National
     Accounts*. <https://unstats.un.org/unsd/Nationalaccount/sna.asp>.
     Sustenta contas coerentes de ativos e passivos e a exigência de uma
     contraparte correspondente para claims reconhecidos.
140. **A/R — United Nations.** *United Nations Framework Classification for
     Fossil Energy and Mineral Reserves and Resources*.
     <https://unstats.un.org/unsd/classifications/Family/Detail/1040>.
     Separa conhecimento geológico, viabilidade técnica/projeto e viabilidade
     econômica/social; base do futuro contrato World-Pack de extração.

141. **A — Grossman, S. J.; Hart, O. D. (1986).** “The Costs and Benefits of
     Ownership: A Theory of Vertical and Lateral Integration.” *Journal of
     Political Economy*, 94(4), 691–719. <https://doi.org/10.1086/261404>.
     Sustenta distinguir controle residual, propriedade e resultado contratual;
     não fornece coeficientes para organizações antigas.
142. **A — Becker, C. D.; Ostrom, E. (1995).** “Human Ecology and Resource
     Sustainability: The Importance of Institutional Diversity.” *Annual
     Review of Ecology and Systematics*, 26, 113–133.
     <https://doi.org/10.1146/annurev.es.26.110195.000553>. Sustenta arranjos
     institucionais plurais e condicionais, em vez de um único tipo fixo de
     organização produtora.

## Regras bibliográficas do projeto

1. Preferir artigo primário, DOI ou publicação institucional oficial.
2. Registrar a obra quando ela alterar uma decisão, mesmo que a conclusão seja
   “não implementar ainda”.
3. Nunca converter correlação empírica em multiplicador causal sem mecanismo.
4. Não transportar coeficientes modernos para sociedades antigas sem
   calibração e análise de sensibilidade.
5. Toda referência usada por uma fórmula implementada deve apontar para o ADR,
   teste ou seção matemática correspondente.
6. Resultados contestados ou dependentes de domínio devem aparecer como limites,
   não como constantes universais.
