**Relatório de encerramento do projeto**

**Resumo executivo**

Este projeto teve por objetivo o desenvolvimento de um robô autônomo do tipo Micromouse, capaz de percorrer um labirinto a partir de um de seus cantos até alcançar, de forma integralmente autônoma, o canto diagonalmente oposto.

Para alcançar esse objetivo, foram definidos como requisitos centrais a navegação autônoma com identificação de paredes, o mapeamento do labirinto e a transmissão de dados de telemetria em tempo real, garantindo que o robô percorra o trajeto de forma confiável e monitorada.

Para atender a esses requisitos, utilizou-se um microcontrolador ESP32 integrado a sensores de detecção de obstáculos e a um encoder para medição de movimento, com acionamento dos motores por meio de uma ponte H, além de ferramentas de modelagem CAD como Fusion 360 e fabricação do chassi por impressão 3D. No desenvolvimento da aplicação web de telemetria, empregou-se TypeScript, com NestJS no backend, Next.js e React no frontend, Prisma e PostgreSQL para persistência dos dados e WebSocket para transmissão em tempo real, além do Docker Compose para integração dos serviços.

Durante o desenvolvimento, o principal desafio consistiu na integração coerente das frentes de hardware, software e mecânica, assegurando o funcionamento coordenado do Micromouse e a execução correta do percurso no labirinto.

**Discussão de resultados**

O Micromouse completou de forma autônoma dois percursos no labirinto físico 4 × 4, um de caminho único e outro com uma bifurcação que levava a um canto diametralmente oposto. Durante as corridas, o robô detectou as paredes, atualizou o mapa e transmitiu os dados de telemetria. A aplicação web exibiu o mapa e o trajeto em tempo real e registrou as corridas para consulta no histórico. O melhor tempo obtido foi de 17 s.

Na montagem, o primeiro chassi precisou ser redimensionado e reimpresso porque o espaço interno era insuficiente para acomodar os componentes eletrônicos e a fiação. A versão ajustada permitiu instalar os componentes com a fixação adequada, e as rodas de silicone apresentaram boa aderência nos ensaios em pista. Durante a integração, foram observadas falhas intermitentes na leitura dos sensores, associadas a maus contatos na protoboard. As conexões foram refeitas, e o firmware passou a frear o robô e reiniciar o sensor quando a leitura era interrompida durante a corrida.

Nos ensaios de navegação, o motor esquerdo apresentou velocidade entre 6% e 18% superior à do direito sob o mesmo comando, o que dificultou principalmente as meias-voltas em becos. Em um dos ensaios, 11 das 12 curvas exigiram uma segunda tentativa. Após a recalibração da odometria e os ajustes no controle de movimento, foram registradas corridas de 63 s, 21 s e 17 s, diante de 112 s em um ensaio anterior. Os tempos melhoraram ao longo dos testes, e a repetibilidade das curvas permaneceu como ponto de ajuste.

O dimensionamento inicial previa uma bateria de 1.500 mAh, mas o fornecedor enviou uma unidade de 2.200 mAh, que foi utilizada no protótipo. A bateria alimentou o robô durante um dia de ensaios intermitentes, com a tensão passando de aproximadamente 8,25 V para 7,2 V e permanecendo acima do limite de bloqueio de 6,6 V. No início, a ativação do Wi-Fi com o robô alimentado pela bateria provocava quedas momentâneas de tensão e reinicializações do ESP32. A instalação de um capacitor de 470 µF e a redução da potência do rádio para 8,5 dBm eliminaram essas reinicializações nos ensaios posteriores, permitindo o acompanhamento da corrida pelo painel.

A definição antecipada do formato de telemetria permitiu desenvolver e testar a aplicação web com um emulador enquanto o robô era montado. A aplicação foi testada com dados emulados para as três dimensões de labirinto e, em um ensaio de carga de 30 minutos, registrou 13.288 amostras sem perdas ou duplicações, com latência interna de 2 ms no percentil 95\.

Por fim, na integração com o robô físico, foi necessário ajustar o tratamento da sequência dos pacotes para que o servidor voltasse a aceitar os dados após uma reinicialização do ESP32. Em um ensaio separado, a interrupção do banco de dados levou à perda de 169 amostras. O armazenamento temporário da telemetria durante essas interrupções permaneceu em aberto, assim como a validação com o robô físico nos labirintos 8 × 4 e 12 × 4\.

**Planejado x realizado**

### Estruturas

| Issue | Atividade | Classificação | Planejado | Realizado |
| :---- | :---- | :---- | :---- | :---- |
| [\#102](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/102) | PROJETO CONCEITUAL ESTRUTURAS | Finalizado | Escrita do projeto conforme solicitado com os dados iniciais das ideias (21/09) | Conforme planejado (28/09) |
| [\#104](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/104) | Escolher material do chassi | Finalizado | Levantamento de materiais e preços para construção do chassi. (13/09) | Conforme planejado, escolha final em ABS (19/09) |
| [\#123](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/123) | Dimensionar Paredes e Piso do labirinto | Finalizado | Dimensionamento do piso e das paredes do labirinto conforme os requisitos. (05/10) | Conforme planejado, cumpriu as conformidades impostas (12/10) |
| [\#124](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/124) | Escolher materiais para Paredes e Pisos | Finalizado | Levantamento de materiais e preços para construção do labirinto. (05/10) | Material adquirido gratuitamente (MDF); Compra das tintas (12/10) |
| [\#125](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/125) | Modelagem 3d(labirinto) | Finalizado | Modelagem 3D do labirinto (05/10) | Como planejado, sendo um labirinto modular (12/10) |
| [\#126](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/126) | Plantas do Labirinto | Finalizado | Fabricação do desenho técnico no Fusion (05/10) | Como planejado (12/10) |
| [\#127](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/127) | Escolhas da roda | Finalizado | Análise de materiais para melhor aderência ao piso (13/09) | Como planejado, com a escolha final sendo de silicone (19/09) |
| [\#152](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/152) | Desenho Técnico | Finalizado | Fabricação do desenho técnico no Fusion (21/09) | Como planejado (27/09) |
| [\#176](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/176) | Corte das chapas | Finalizado | Levar as chapas para a marcenaria, onde serão cortadas. (12/10) | Como planejado (31/10) |
| [\#180](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/180) | Cad do chassi | Finalizado | Modelagem 3D do chassi (21/09) | Conforme planejado com posterior redução de tamanho (27/09) |
| [\#182](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/182) | Cad da roda boba | Finalizado | Modelagem 3D da roda boba (21/09) | Conforme planejado com posterior aumento de tamanho (27/09) |
| [\#183](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/183) | Junção paredes e piso | Finalizado | Ligação de paredes da borda e piso de MDF pelo marceneiro com paredes móveis (12/10) | Conforme planejado (31/10) |
| [\#185](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/185) | Cad da base da roda boba | Finalizado | Modelagem 3D da base da roda (21/09) | Conforme planejado (27/09) |
| [\#186](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/186) | Cad da fixação do motor | Finalizado | Modelagem 3D da fixação dos motores (21/09) | Conforme planejado (27/09) |
| [\#189](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/189) | Cad da trava dos sensores | Finalizado | Modelar uma peça que prenderia os sensores (28/10) | A trava não foi uma peça independente e passo a ser embutida no próprio chassi (04/11) |
| [\#190](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/190) | Pintura do labirinto | Finalizado | Aplicação da spray no piso e nas paredes do labirinto, a fim de cumprir os requisitos. | Como planejado |
| [\#192](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/192) | Cad da roda | Finalizado | Modelagem 3d das rodas. | Como planejado |
| [\#199](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/199) | Dimensionar berço do motor | Finalizado | Dimensionar um suporte para fixar o motor no chassi (16/09 \- 28/09) | Como planejado (16/09 \- 28/09) |
| [\#205](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/205) | Instalação dos componentes eletrônicos | Finalizado | Alocar os componentes eletrônicos pelo chassi (26/10 \- 29/10) | Os componentes eletrônicos não se alocaram bem no espaço do chassi (26/10 \- 29/10) |
| [\#207](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/207) | Modelagem do chassi | Finalizado | Modelagem 3d do chassi pelo Fusion considerando a acomodação dos componentes. (21/09- 27/09) | Como planejado, mas posteriormente repensamos o chassi (21/09- 27/09) |
| [\#208](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/208) | Alinhamento das rodas | Finalizado | Alinhar as rodas no Fusion (21/09 \- 27/09) | Como planejado (21/09 \- 27/09) |
| [\#209](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/209) | Suportes das rodas | Finalizado | Modelar Suporte das rodas no Fusion (5/10 \- 8/10) | Como planejado (5/10 \- 8/10) |
| [\#229](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/229) | Suporte da bateria | Finalizado | Dimensionar onde a bateria ficaria no chassi (5/10 \- 8/10) | O suporte da bateria deixou de ser no segundo andar e foi para o primeiro além de mudar a sua construção (5/10 \- 8/10) |
| [\#288](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/288) | Teste de fixação e suportes | Finalizado | Testar a fixação dos componentes e possíveis movimentações do chassi após perturbações/ movimentos. (19/10 \- 25/10) | Como planejado (19/10 \- 25/10) |
| [\#289](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/289) | Teste de atrito das rodas e compatibilidade com o piso do labirinto | Finalizado | Obtenção do coeficiente de atrito por meio de um plano inclinado e verificação da iminência de movimento. (19/10 \- 25/10) | Como planejado (19/10 \- 25/10) |
| [\#291](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/291) | Verificação das dimensões | Finalizado | Medição e validação das dimensões dos componentes da impressão 3D. (19/10 \- 25/10) | Como planejado (19/10 \- 25/10) |
| [\#292](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/292) | Teste de rotação do chassi no labirinto | Finalizado | Testar a eficácia da rotação do chassi completo por célula no labirinto. (19/10 \- 25/10) | Foi constatado a necessidade de reavaliar o tamanho do chassi (19/10 \- 25/10) |
| [\#314](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/314) | Realocação da bateria no primeiro andar do chassi | Finalizado | Redimensionar encaixe da bateria e realocação da acomodação. (26/10 \- 4/11) | Como planejado (26/10 \- 4/11) |
| [\#315](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/315) | Aproximação dos encoders | Finalizado | Aproximar os encoders no chassi (26/10 \- 4/11) | Como planejado (26/10 \- 4/11) |
| [\#316](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/316) | Redimensionamento do primeiro andar | Finalizado | Remodelagem 3d do primeiro andar, a fim de comportar todos os componentes. (26/10 \- 4/11) | Como planejado (26/10 \- 4/11) |
| [\#317](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/317) | Refazer suporte dos sensores | Finalizado | Dimensionar o suporte e fixação dos sensores. (26/10 \- 4/11) | Como planejado (26/10 \- 4/11) |
| [\#318](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/318) | Redimensionamento do segundo andar | Finalizado | Remodelagem 3d do segundo andar, a fim de comportar todos os componentes. (26/10 \- 4/11) | Como planejado (26/10 \- 4/11) |
| [\#319](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/319) | Calcular posições dos parafusos no segundo andar | Finalizado | Atualizar posições dos parafusos no cad, de forma a comportar os componentes eletrônicos. (26/10 \- 4/11) | Como planejado (26/10 \- 4/11) |
| [\#320](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/320) | Relocalizar os furos no segundo andar | Finalizado | Redimensionamento dos furos do segundo andar para alocação dos fios. (26/10 \- 4/11) | Como planejado (26/10 \- 4/11) |
| [\#321](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/321) | Reimpressão do chassi | Finalizado | Combinar reeimpressão 3d do chassi. (2/11 \- 8/11) | Houveram problemas com a impressora 3D, mas não atrasou a entrega (2/11 \- 8/11) |
| [\#358](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/358) | Recomendação do Fusion | Finalizado | Levantamento de todas as recomendaçõ e es de projeto para o Relatório de encerramento. (09/11 \- 15/11) | Como planejado (09/11 \- 15/11) |
| [\#360](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/360) | Escrita sobre integração com Hardware | Finalizado | Descrição da recomendação sobre a integração com Hardware para o relatório de encerramento (09/11 \- 15/11) | Como planejado (09/11 \- 15/11) |
| [\#362](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/362) | Escrever sobre rotação do chassi no labirinto | Finalizado | Descrição da recomendação sobre a rotação do chassi para o relatório de encerramento (09/11 \- 15/11) | Como planejado (09/11 \- 15/11) |
| [\#363](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/363) | Escrever sobre roda boba | Finalizado | Descrição da recomendação sobre a roda boba para o relatório de encerramento (09/11 \- 15/11) | Como planejado (09/11 \- 15/11) |
| [\#364](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/364) | Escrever sobre a roda de silicone | Finalizado | Descrição da recomendação sobre a roda de silicone para o relatório de encerramento (09/11 \- 15/11) | Como planejado (09/11 \- 15/11) |
| [\#365](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/365) | Escrever sobre tamanho da fiação | Finalizado | Descrição da recomendação sobre o tamanho da fiação para o relatório de encerramento (09/11 \- 15/11) | Como planejado (09/11 \- 15/11) |
| [\#366](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/366) | Escrever sobre a passagem da fiação | Finalizado | Descrição da recomendação sobre tolerância do furo para o relatório de encerramento (09/11 \- 15/11) | Como planejado (09/11 \- 15/11) |
| [\#367](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/367) | Escrever sobre quantidade de parafusos | Finalizado | Descrição da recomendação sobre tolerância do furo para o relatório de encerramento (09/11 \- 15/11) | Como planejado (09/11 \- 15/11) |
| [\#368](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/368) | Escrever sobre tolerância do tamanho do furo | Finalizado | Descrição da recomendação sobre tolerância do furo para o relatório de encerramento (09/11 \- 15/11) | Como Planejado (09/11 \- 15/11) |

### Hardware

| Issue | Atividade | Classificação | Planejado | Realizado |
| :---- | :---- | :---- | :---- | :---- |
| \#173 | Definição de requisitos do Hardware | Finalizado | Levantar os requisitos de hardware (09/09–14/09) | Concluído (01/10) |
| \#134 | Seleção dos componentes | Finalizado | Escolher os componentes (16/09–18/09) | Concluído (30/09). Depois, BMI088 → MPU6050, TB6612FNG → L298N e 4 → 3 VL53L0X |
| \#137 | Diagrama de blocos | Finalizado | Diagrama dos subsistemas (25/09–27/09) | Cinco subsistemas em draw.io (29/09) |
| \#136 | Diagrama elétrico | Finalizado | Esquemático no KiCad (21/09–27/09) | Concluído (29/09). Não foi atualizado com as mudanças da montagem (XSHUT no IO32, encoders trocados de porta) |
| \#135 | Orçamento | Finalizado | Orçamento dos componentes (25/09) | Concluído (30/09) |
| \#101 | Projeto conceitual de eletrônica | Finalizado | Entrega do projeto conceitual (21/09–28/09) | Concluído (30/09) |
| \#155 | Simulação do circuito | Finalizado | Simular alimentação, níveis lógicos e consumo (30/09–02/10) | Simulação no KiCad (05/10) |
| \#156, \#157, \#158, \#163 | Placa de distribuição de energia e PCB | Descontinuado | Projetar e fabricar a placa de distribuição e, se viável, uma PCB (02/10–14/10) | Descontinuado. A montagem foi feita em protoboard, com os módulos e jumpers |
| \#161 | Compra dos componentes | Finalizado com atraso | Comprar os componentes (02/10–03/10) | Concluído (12/10) |
| \#160, \#159 (\#230–\#245) | Arquitetura e código do microcontrolador | Finalizado com atraso | Arquitetura, drivers, navegação, telemetria e CI (30/09–12/10) | Concluído (19/10): drivers, Flood Fill, PID, odometria, telemetria e testes native |
| \#270–\#279 | Testes dos drivers na placa | Finalizado | Testes 3.1 a 3.18 | Executados em 22/10 (issues fechadas em 25/10). Cinco testes adiados para o robô montado |
| \#164 | Implementação do código no microcontrolador | Finalizado com atraso | Gravar e validar o firmware no hardware montado (15/10–19/10) | Concluído (23/11) |
| \#312, \#313 | Ressoldagem e pinos nos fios do motor/encoder | Finalizado | Não previsto | Concluído (03/11) |
| \#330 → \#329 | Montagem no chassi (antigo → novo) | Finalizado | Montar o circuito no chassi | Os componentes não couberam no chassi antigo (03/11). Remontado no novo chassi (09/11) |
| \#205 | Instalação dos componentes eletrônicos | Finalizado | 12/11–16/11 | Concluído (09/11) |
| \#331 | Solda dos jumpers de extensão | Finalizado | Não previsto | Concluído (23/11) |
| \#332 | Cálculo do RPM dos motores | Finalizado | Pedido da equipe de Estruturas | Concluído (23/11) |
| \#252 | PID e regras da bateria no robô | Finalizado | Duty pela tensão do INA219 e bloqueio em 6,6 V | Concluído (23/11) |
| \#165 | Integração hardware/software | Finalizado com atraso | 18/10–21/10, replanejado para 20/10–30/10 | Concluído (23/11) |
| \#334, \#335 | Matriz de riscos e reavaliação | Finalizado | Riscos R1 a R16 | Concluído (04/11 e 23/11) |
| \#220 | Ensaios finais de navegação | Finalizado | Corridas com telemetria nos labirintos disponíveis | Concluído no 4x4, com mapa e trajeto ao vivo no dashboard (24/11) |
| \#168, \#170, \#171, \#162 | Ajustes finais e montagem física | Em andamento | 21/10–02/12 | Ainda abertas no board |

Objetivos, prazos, orçamento e escopo de Hardware

| ITEM | PLANEJADO | REALIZADO |
| :---- | :---- | :---- |
| Objetivos | Robô autônomo resolvendo os três labirintos (4x4, 8x4 e 12x4), com telemetria em tempo real no sistema web | 4x4 resolvido de forma autônoma (melhor corrida em 17 s), com o mapa e o trajeto aparecendo ao vivo no dashboard. 8x4 e 12x4 não foram testados com o robô físico |
| Prazos | Integração hardware/software de 18/10 a 21/10, depois replanejada para 20/10 a 30/10 | Integração concluída em 23/11. Os ajustes finais (\#168, \#170 e \#171) seguem em andamento |
| Orçamento | ESP32 (R\$ 80,00), VL53L0X (R\$ 120,00), BMI088 (R\$ 60,00), módulo SD (R\$ 20,00) e extras (R\$ 80,00), total de R\$ 360,00, sem valor definido para a ponte H | Compra única de R\$ 163,00 para os componentes eletrônicos. O MPU6050 e a ponte H L298N foram emprestados, sem custo |
| Escopo | Placa de distribuição de energia ou PCB, 4 VL53L0X, IMU BMI088, ponte H TB6612FNG e armazenamento em microSD | PCB descontinuada e montagem em protoboard. Ficaram 3 VL53L0X, o MPU6050 e a L298N. O microSD foi validado só na bancada, e nas corridas o registro ficou na flash do ESP32, sem utilizar o microSD de fato |

### Software

| Issue | Atividade | Classificação | Planejado | Realizado |
| :---- | :---- | :---- | :---- | :---- |
| \#143 | Backlog, EAP e Requisitos de Software | Finalizado | Mapeamento inicial dos RFs, RNFs e pacotes de trabalho da equipe. | Concluído em 29/09/2026 |
| \#144 | Modelagem UML | Finalizado | Diagramas de classes, atividades e sequência para arquitetura de software. | Concluído em 22/09/2026 |
| \#148 | Prototipagem de Interface (Figma) | Finalizado | Protótipo de alta fidelidade das telas de Dashboard e Histórico. | Concluído em 27/09/2026 |
| \#146 | Documento de Arquitetura (Visões 4+1) | Finalizado | Especificação arquitetural do ecossistema e script gerador de mock preliminar. | Concluído em 28/09/2026 |
| \#213 | Setup do Repositório (NestJS \+ Next.js) | Finalizado | Inicialização das pastas base, monorepo com TypeScript e linter/prettier. | Concluído em 02/10/2026 |
| \#214 | Configuração do Prisma ORM e Banco | Finalizado | Modelagem das entidades relacionais (Run, TelemetrySample, Maze) no PostgreSQL. | Concluído em 06/10/2026 |
| \#204 / \#249 | Gateway WebSocket de Ingestão (/ingest) | Finalizado | Servidor WebSocket para receber telemetria do robô físico na porta 3001\. | Concluído em 11/10/2026 |
| \#175 | Integração Socket.IO e Telas de Histórico | Finalizado | Difusão em tempo real do backend para o navegador e listagem de corridas. | Concluído em 19/10/2026 |
| \#174 | Regras de Negócio e Rotas REST | Finalizado | Endpoints de consulta de histórico (GET /runs, GET /runs/best, GET /runs/:id). | Concluído em 18/10/2026 |
| \#215 / \#216 | UI Base e Dashboard de Telemetria | Finalizado | Painel interativo com velocímetro, bateria e controles de status. | Concluído em 17/10/2026 |
| \#217 | Mapa do Labirinto e Trajeto em SVG | Finalizado | Renderização gráfica do labirinto com paredes dinâmicas e rastro do robô. | Concluído em 21/10/2026 |
| \#257 | Emulador do Robô Micromouse (10 Hz) | Finalizado | Script mock avançado simulando o robô físico para destravar testes. | Concluído em 21/10/2026 |
| \#258 / \#294 | Integração Real Frontend X Backend REST | Finalizado | Tela de histórico consumindo os dados diretamente da API do NestJS. | Concluído em 25/10/2026 |
| \#218 | Testes Funcionais e Ajustes de Bugs | Finalizado | Execução de ensaios completos com emulador e medição de cobertura de código. | Concluído em 29/10/2026 |
| \#295 / \#309 | Testes Responsivos e Fidelidade Visual | Finalizado | Suíte de testes automatizados de layout em múltiplos viewports e matriz Figma. | Concluído em 28/10/2026 |
| \#310 | Otimização de Banco e Healthcheck | Finalizado | Índices para consultas de telemetria rápida e rota /health. | Concluído em 04/11/2026 |
| \#219 | Deploy em Nuvem pública (Render/Vercel) | Finalizado | Publicação do sistema em serviços em nuvem gratuitos para acesso remoto. | Concluído em 04/11/2026 |
| \#372 | Correção de Reinício do Robô e Retorno | Finalizado | Tratar reconexão da placa com seq zerado e retorno à origem (GOAL\_REACHED). | Concluído em 17/11/2026 |
| \#187 / \#165 | Integração Hardware X Software | Finalizado | Conexão do ESP32 físico via Wi-Fi no Gateway /ingest e ensaios no labirinto. | Concluído em 21/11/2026 |
| \#386 | Transmissão Dinâmica do Labirinto e Bateria | Finalizado | Robô informa dimensão (4x4, 8x4, 12x4) e telemetria com cores de carga. | Concluído em 24/11/2026 |

### Energia

| Issue | Atividade | Classificação | Planejado | Realizado |
| :---- | :---- | :---- | :---- | :---- |
| [\#103](https://github.com/fcte-pi1/2026.2_PI1_Grupo2_Hilmer/issues/102) (\#114, \# 110, \#109, \#108, \#107, \#106 | PROJETO CONCEITUAL ENERGIA | Finalizado | Escrita do projeto conforme solicitado com os dados iniciais das ideias (21/09) | Conforme planejado (28/09) |
| \#262 | Primeira versão do relatório de encerramento | Finalizado | Adiantamento com dados do projeto conceitual (14/10) | Conforme planejado (18/10) |
| \#282 | Compra presencial dos componentes | Finalizado | Compra de componentes restantes (19/10) | Conforme planejado (19/10) |
| \#193 | Verificação da proteções elétricas | Finalizado com atraso | Verificação e documentação da integridade da proteção elétrica (19/10) | Postado no Drive 2 sprints depois (Sprint 9\) (06/11) |
| \#212 | Teste do carregamento da bateria | Finalizado com atraso | Documentação da adequação do carregador e tempo de carregamento (19/10) | Postado no Drive 2 sprints depois (Sprint 9\) (06/11) |
| \#195 | Verificação da autonomia em operação real | Finalizado | Documentação da quantidade de voltas possíveis com carga disponível (19/10) | Verificação da autonomia da bateria em testes reais de funcionamento, com acompanhamento da tensão e da quantidade estimada de corridas por carga. (23/11) |
| \#197 | Relatório de validação energética | Finalizado | Reunião dos resultados dos testes de Energia (19/10) | Relatório finalizado após a obtenção dos resultados dos outros testes de energia (23/11) |
| \#191 | Medição do consumo em repouso e em operação real | Finalizado | Documentação do consumo durante operação e repouso do eletrônico completo (19/10) | Medição do consumo do sistema eletrônico completo em repouso e durante a operação, com registro dos valores obtidos pela INA219. (23/11) |
| \#184 | Montagem e conexão do sistema de alimentação do protótipo | Finalizado | Conexão do protótipo com sistema energético (19/10) | Feito dentro do fluxo de atividade de eletrônica (06/11) |
| \#188 | Testes do barramento de alimentação | Finalizado | Verificar se as tensões do barramento estão adequadas (19/10) | Feito dentro do fluxo de atividade de eletrônica (06/11) |
| \#194 | Verificação da temperatura dos componentes de potência | Finalizado | Verificar oscilações anormais em componentes integrados (19/10) | Feito no período de testes de integração (18/11) |
| \#196 | Verificação da estabilidade energética durante a navegação | Finalizado | Verificar oscilações anormais em eletrônico integrado (19/10) | Feito dentro do fluxo de atividade de eletrônica (06/11) |
| \#325 | Atualização do esquemático elétrico | Finalizado | Atualização do esquemático elétrico em relação a capacitores (28/09) | Montagem do protótipo mostrou que a atualização foi desnecessária (03/11) |
| \#342 | Matriz de riscos sprint 8 | Finalizado | Atualização dos riscos para próxima sprint (28/10) | Conforme planejado (02/11) |
| \#327 | Atualização do documento de testes | Finalizado | Atualização do documento de teste (04/11) | Alguns testes inicialmente não puderam ser feitos de forma prática, mas eles foram realizados nos testes de integração e documentados (23/11) |
| \#311 | Atualização do teste de carregamento | Finalizado | Atualização do documento de teste com os resultados dos testes de carregamento (28/11) | Conforme planejado (02/11) |
| \#344 | Matriz de riscos sprint 9 | Finalizado | Atualização dos riscos para próxima sprint (04/11) | Conforme planejado (09/11) |

### Comparativo financeiro — orçamento previsto e gastos realizados

| Categoria | Item | Qtd. prevista | Previsto (R\$) | Realizado (R\$) |
| :---- | :---- | :---- | :---- | :---- |
| Serviços | Consumíveis de impressão | 1 | 25,00 | 60 |
| Serviços | Frete/deslocamento | 1 | 30,00 | OBS 1 |
| Mecânica | Rodas StickyMAX \+ motores N20 | 2 rodas \+ 2 motores | 160,00 | 99,45 |
| Mecânica | Roda boba | 1 | 7,90 | 11,70 |
| Mecânica | Filamento PLA | 1 kg | 85,00 | OBS 2 |
| Labirinto | Chapas de MDF 3 mm | 10 | 15,49 | Gratuito |
| Labirinto | Tinta spray vermelha | 3 | 33,00 | Não adquirido |
| Mecânica | Parafusos, porcas e arruelas | 1 kit | 15,96 | 14 |
| Hardware | ESP32 DevKit | 2 | 80,00 | OBS 3 |
| Hardware | Sensores VL53L0X | 4 | 120,00 | OBS 3 |
| Hardware | IMU BMI088 | 2 | 60,00 | Trocado pelo MPU |
| Hardware | Ponte H | 1 | Valor ambíguo no PDF | OBS 3 |
| Hardware | Módulo cartão SD | 1 | 20,00 | OBS 3 |
| Hardware | Componentes extras | 1 | 80,00 | OBS 3 |
| Energia | Bateria LiPo 2S 7,4 V | 1 | 160,00 | 168,71 |
| Energia | Regulador LM2596 | 1 | 21,00 | OBS 3 |
| Energia | Conector JST-XT30 | 1 | 15,50 | Com a bateria |
| Energia | Fusível 4 A | 1 | 1,00 | Pendente |
| Energia | Fusível 3 A | 1 | 1,50 | Pendente |
| Energia | Porta-fusível | 2 | 1,80 | A conferir\* |
| Energia | Capacitor 100 nF | 16 | 4,48 | A conferir\* |
| Energia | Capacitor cerâmico 22 µF | 1 | 1,75 | Pendente |
| Energia | Capacitor eletrolítico 47 µF | 1 | 0,65 | Pendente |
| Energia | Capacitor eletrolítico 100 µF 10 V | 1 | 0,50 | Pendente |
| Energia | Capacitor eletrolítico 100 µF 16 V | 1 | 0,75 | Pendente |
| Energia | Capacitor eletrolítico 220 µF | 1 | 0,40 | Pendente |
| Energia | Capacitor eletrolítico 470 µF | 1 | 0,90 | Pendente |
| Energia | Capacitor eletrolítico 1000 µF | 1 | 1,33 | Pendente |
| Energia | Diodo TVS SMAJ8.5A | 1 | 3,20 | Pendente |

### Comparativo financeiro — orçamento não previsto e gastos realizados

| Categoria | Item | Qtd. prevista | Previsto (R\$) | Realizado (R\$) |
| :---- | :---- | :---- | :---- | :---- |
| Estruturas | Cartolina vermelha | 1 | Não pesquisado previamente | Gratuito |
| Estruturas | Spray Preto | 1 | Não pesquisado previamente | 22,90 |
| Estruturas | Reimpressão chassi | 1 | Não pesquisado previamente | 15 |
| Serviço | Montagem labirinto | 1 | Não pesquisado previamente | 240 |
| Energia | Carregador bateria | 1 | Não pesquisado previamente | 71,38 |
| Energia | Transistor |  | Não pesquisado previamente | 14,14 |
| Hardware | MPU | 1 | Não pesquisado previamente | Gratuito |

Observações sobre o comparativo financeiro

OBS 1 — Todos os custos de frete e deslocamento já estão incluídos nos valores das respectivas compras, não sendo contabilizados separadamente.

OBS 2 — O custo do filamento PLA já está incluído no valor do serviço de impressão 3D, não devendo ser contabilizado separadamente nos gastos realizados.

OBS 3 — Os componentes eletrônicos identificados com esta observação foram adquiridos em uma única compra, cujo valor total foi de R\$163,00. Esse valor corresponde ao conjunto dos componentes, não devendo ser contabilizado individualmente para cada item.

**Recomendações para projetos futuros**

Antes de imprimir o chassi, vale conferir no CAD se os componentes eletrônicos cabem, por onde os cabos vão passar e se o robô consegue girar dentro da célula. Também é importante considerar as tolerâncias da impressão 3D para evitar problemas de encaixe. Na montagem, recomenda-se soldar as conexões, prender os cabos e prever capacitores de desacoplamento na alimentação. Sempre que houver mudança de componente, é melhor atualizar o esquemático, a lista de compras e o orçamento juntos.

Outra recomendação é montar o protótipo completo mais cedo e testá-lo com a bateria, os motores e o Wi-Fi funcionando ao mesmo tempo. A equipe pode combinar desde o início quais dados o robô vai enviar e em que formato, para testar a aplicação web com o emulador enquanto o robô ainda está sendo montado. Isso dá tempo para testar a conexão sob carga, a reconexão após uma queda e o que acontece com os dados quando o banco fica indisponível. Fazer esses testes em dupla, com uma pessoa do firmware e outra da aplicação web, ajuda a identificar em que ponto a falha acontece.

**Questões em aberto**

Permaneceram em aberto os ensaios com o robô físico nos labirintos 8 × 4 e 12 × 4, o ajuste das manobras para melhorar a repetição das curvas e a verificação da estabilidade da conexão Wi-Fi na presença de outras redes. Ainda faltou incorporar a navegação ao firmware principal, atualizar o esquemático elétrico conforme a montagem final e concluir os testes do INA219 sob carga e do cartão microSD com dados reais. Também restou medir a autonomia em operação contínua até o bloqueio por baixa tensão e verificar diretamente a estabilidade das tensões de alimentação em diferentes condições de operação. No que diz respeito à aplicação web, as pendências incluíram: implementar o armazenamento temporário das amostras de telemetria durante indisponibilidades do banco de dados, automatizar os testes do painel e do histórico pela interface e aprimorar o indicador de reconexão. 

**Conclusões**

O Micromouse demonstrou navegação autônoma em pista física 4 × 4 e 4 x 8 e o funcionamento conjunto da alimentação, do controle embarcado e do monitoramento web. Apesar dos ensaios com o robô montado revelarem falhas de contato e alimentação que os testes não haviam mostrado, foi possível corrigir os reinícios e concluir corridas com telemetria ao vivo. Dessa forma, o Micromouse conseguiu completar a missão e cumprir com seus requisitos no dia da entrega.

