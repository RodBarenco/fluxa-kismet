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
9. **R — Leslie, P. H. (1945).** “On the Use of Matrices in Certain Population
   Mathematics.” *Biometrika*, 33(3), 183–212.
   <https://doi.org/10.1093/biomet/33.3.183>.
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
    coeficientes de cultura e balanço hídrico, ainda não implementados.
13. **R — Doorenbos, J.; Kassam, A. H. (1979).** *Yield Response to Water*.
    FAO Irrigation and Drainage Paper 33.
    <https://www.fao.org/4/i2800e/i2800e00.htm>. Fonte da relação entre
    evapotranspiração e rendimento, ainda não implementada.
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

91. **A/R — Koster, J. M. et al. (2020).** “The Life History of Human
    Foraging: Cross-Cultural and Individual Variation.” *Science Advances*,
    6(26), eaax9070. <https://doi.org/10.1126/sciadv.aax9070>. Cerca de 23 mil
    registros de caça de mais de 1.800 pessoas em 40 locais mostram pico médio
    entre 30 e 35 anos, manutenção de habilidade por boa parte da vida adulta e
    grande heterogeneidade individual e local; sustenta curvas de tarefa, não
    uma faixa ativa universal.
92. **A/R — Gurven, M.; Kaplan, H.; Gutierrez, M. (2006).** “How Long Does It
    Take to Become a Proficient Hunter? Implications for the Evolution of
    Extended Development and Long Life Span.” *Journal of Human Evolution*,
    51(5), 454–470. <https://doi.org/10.1016/j.jhevol.2006.05.003>. Distingue
    maturidade corporal de competência aprendida e impede usar idade ou força
    como proxy único de produtividade.
93. **A/R — Lew-Levy, S. et al. (2022).** “Socioecology Shapes Child and
    Adolescent Time Allocation in Twelve Hunter-Gatherer and Mixed-Subsistence
    Forager Societies.” *Scientific Reports*, 12, 8054.
    <https://doi.org/10.1038/s41598-022-12217-1>. Base comparativa de 690 jovens
    de 3–18 anos para cuidado, produção de alimento, trabalho doméstico e
    brincadeira; evidencia variação ecológica e cultural da contribuição jovem.
94. **A/R — Froehle, A. W. et al. (2019).** “Physical Activity and Time
    Budgets of Hadza Forager Children: Implications for Self-Provisioning and
    the Ontogeny of the Sexual Division of Labor.” *American Journal of Human
    Biology*, 31(1), e23209. <https://doi.org/10.1002/ajhb.23209>. Quantifica
    mudanças por idade, sexo, atividade dentro/fora do acampamento e retorno
    energético; não é perfil transferível automaticamente a agricultores.
95. **A/R — Gurven, M.; Jaeggi, A. V.; Kaplan, H.; Cummings, D. (2013).**
    “Physical Activity and Modernization among Bolivian Amerindians.” *PLOS
    ONE*, 8(1), e55679. <https://doi.org/10.1371/journal.pone.0055679>. Registra
    orçamento de atividades Tsimane por idade, sexo, estação, produção direta,
    cuidado e processamento doméstico, mostrando que atividade e tipo de tarefa
    mudam ao longo da vida.
96. **A/R — Codding, B. F.; Bliege Bird, R.; Bird, D. W. (2011).**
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
99. **A/R — Humphries, J. (2010).** *Childhood and Child Labour in the British
    Industrial Revolution*. Cambridge University Press.
    <https://doi.org/10.1017/CBO9780511780455>. Combina análise quantitativa e
    qualitativa de mais de 600 autobiografias operárias para estimar idade de
    início, ocupações, aprendizagem e escolarização. Sustenta perfis históricos
    de trabalho infantil dependentes de família, setor, tecnologia e período,
    não uma participação infantil fixa ou universal.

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
