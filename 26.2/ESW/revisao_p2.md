# Tópicos

- Projeto (design) de Software
  - princípios
  - interfaces
  - modelos
- Arquitetura de Software
  - padrões de arquitetura
    - MVC
    - Cliente-Servidor
    - Camadas
    - Dutos e Filtros
- Qualidade
  - modelo de qualidade
  - gerenciamento e controle de qualidade
- Teste
- Revisão
  - Inspeção
  - Walkthrough
  - Revisão por dupla e individual
- Manutenção


# Questionário ESW P2

## Design / Projeto de software

- atividades de design
- princípios de projeto (SWEBOK)
- aspectos chave de projeto (SWEBOK)
- grau de acoplamento (+ redução, exemplos)
- grau de coesão (+ maximização, exemplos)
- interface

<br>

### Arquitetura de software

- defina arquitetura de software
- atividades design de arquitetura
- projeto detalhado de software
- requisitos relacionados (que afetam definição de arq.)
- defina visão de arquitetura
- visões de arquitetura do modelo 4 + 1
- características da linguagem de definição de arquitetura (ADL)
- módulo (em projeto)

### Modelos

- princípios de projeto orientado a objetos

construir e descrever
- diagrama de arquitetura com módulos e classes UML
- diagrama de classes UML
- diagrama de sequência
- diagrama de atividades
- diagrama de estados

### Interface com o usuário

- atividades do processo de design de UI

defina e exemplifique
- wireframe
- mockup
- storyboard

### Banco de dados

- princípios do processo de projeto físico de BD
- atividades do processo de projeto físico de BD
- construa diagrama de projeto físico de BD

### Estilos e padrões

- estilo de arquitetura

descreva e exemplifique os estilos
- MVC (model-viewer-controller)
- dutos e filtros
- cliente-servidor (vantagens e desvantagens)
- orientado a serviço
- embasado em microserviços

- padrão de projeto

descreva propósito e estrutura dos padrões
- Builder
- Singleton
- Facade
- Command
- Abstract Factory
- Observer
- State

## Qualidade

defina
- qualidade
- atributo de qualidade
- garantia da qualidade
- controle da qualidade
- 5 atributos de qualidade

<br>

- relacione elementos de arcabouço de garantia de qualidade
- elementos de plano de qualidade
- elementos do modelo de qualidade McCall

## Teste (verificação e validação)

- atividades do processo de teste \
  algumas atividades do processo de teste são a operação de itens a serem testados, monitoramento de seus resultados e execução, detecção de discrepâncias nos resultados obtidos e avaliação do item em respeito a adequação a requisitos (funcionais ou não-funcionais) ou características desejadas do item de software

  melhor: \
  as atividades de processo de teste são
  - planejamento e projeto de teste, delimitando objetivo e formas de atingí-lo
  - construção de procedimento de teste, caso de teste e código de caso de teste
  - criar e preparar dados de entrada de teste
  - executar e observar teste
  - analisar discrepância entre resultados obtidos e esperados

- teste \
  atividade em que se executa sistema ou componente em condições especificadas, medições são feitas e é feita uma avaliação do objeto de teste. ou conjunto de casos de testes e procedimentos

- testabilidade \
  capacidade de item de software de permitir a delimitação de um objetivo de teste o projeto de um teste para avaliar sua adesão a requisito


defina e exemplifique testes de
- unidade \
  teste de elemento de software de baixo nível de granularidade, isolado de outras unidades com fim de avaliação de implementação de baixo nível \
  por exemplo, pode-se testar uma classe para atestar a corretude de seus métodos, performance de execução, testando variadas entradas e condições de execução

- integração \
  teste de um conjunto de componentes de software integrados para avaliar interfaces e operação coordenada, diagnosticando satisfatibilidade a casos de uso esperados do software \
  por exemplo, pode-se testar um módulo de sistema, atestando adequação dos seus serviços oferecidos aos requisitos e expectativas  de usuário

  - estratégia top-down exige mais stubs, componentes temporários que emulam os elementos de baixo nível que serão eventualmente implementados, seguindo a integração já projetada
  - estratégia bottom-up exige mais drivers, interfaces temporárias que emulam a integração dos componentes de mais baixo nível
  - estratégia híbrida procura reduzir necessidade de stubs e drivers, 

- sistema \
  teste completo do produto, após integração. avalia a experiência de uso e adequação a cenários de uso estabelecidos, detectando defeitos de mais alto nível do software

- aceitação \
  teste que verifica especificamente se produto satisfaz critérios de aceitação, de forma a determinar se cliente aceita o produto

- fumaça \
  teste não exaustivo do produto em alto nível de abstração, com foco na aceitabilidade dos cenários de uso comuns do produto e em detectar defeitos inaceitáveis para o cliente, para então eliminar esses defeitos críticos. busca verificar se principais funcionalidades estão presentes de maneira funcional e se sistema está estável

- alfa \
  teste com público fechado, usuários reais do produto de confiança dos responsáveis pelo produto. promove usos não esperado do produto pelos desenvolvedores, com cenários de uso só possíveis em utilização real do produto

- beta \
  teste com potenciais usuários do produto em estágio avançado de desenvolvimento, após teste alpha. distribuição limitada do produto com espera de feedback

- (regressão) \
  teste que avalia se modificações realizadas não causam defeitos inesperados que afetem a adequação aos requisitos de software

<br>

- uso de teste de fumaça em projeto de código aberto \
  pode ser feito para analisar uma nova versão do sistema, de forma a avaliar se é estável e suficientemente satisfatória para distribuir para a comunidade. em geral, é estabelecida uma janela de testes, em que são coletados defeitos reportados em testes e uso do produto; os defeitos reportados na janela são corrigidos e, se não surgir mais nenhuma falha grave, a versão é considerada estável e suficiente para uso amplo

- descreva e exemplifique duas classes de ferramenta de teste


- elementos de plano de teste

- atividades do processo de inspeção
  - seleção de artefatos para inspeção
  - gerenciamento de prazos e processo de inspeção
  - preparar artefato para inspeção e sua apresentação
  - identificação de defeitos e sugestão de correções
  - entender, apresentar e interpretar artefato

- atividades do processo de walkthough
  - apresentação de visão geral de artefato revisado e aspectos em consideração
  - coleta de comentários
  - documentação dos defeitos encontrados
  - distribuição de relatório, sem checklists ou dados coletados

- análise estática automatizada
  análise detecta erros de léxicos e de sintaxe, corrigindo erros de digitação, previnindo erros de compilação e promovendo padronização de itens de software e implementação

defina e apresente situação de uso
- teste de caixa branca \
  teste que analisa estrutura de item de software testado, avaliando chamadas de procedimento, troca de mensagens, organização e implementação de componentes \
  um exemplo pode ser o teste de um módulo controlador de transações bancárias, no qual se avalia se os métodos são bem formados, utilizam mensagens estruturadas e padronizadas, se cada procedimento respeita a função a ele delegada, além de testar corretude

- teste de caixa preta
  teste que enfoca o comportamento de componente de software, sem analisar estrutura e execução interna; avalia relação entre entrada e saída de dados do componente e corretude dos resultados


<br>

- técnica de projeto baseado em classes de equivalência
  projeto de casos de teste delimita classes de entrada com base em casos de borda, agrupando entradas que produzem resultados similares ou são tratados de forma semelhante, testando como software lida com cada classe/partição de entrada; reduz os casos de teste aos essenciais e talvez com resultados potencialmente inesperados

- técnica de projeto de teste estrutural

- critério de cobertura
  permite avaliar completude do teste, estabelecendo mínimo de casos de execução considerados ou porcentagem de código testado

- critérios de cobertura para teste de caixa branca
  alguns critérios possíveis são
  - número de linhas executadas
  - quantidade de funções ativadas e retornos realizados
  - caminhos de execução tomados

- processo de construção de teste a partir de casos de uso
  descrição de cenários de execução de componente ou sistema, definição de comportamento requerido do sistema, teste considerando ações de atores e resposta esperada do sistema

## Processo de software, Evolução e Manutenção

- maturidade do processo de software

- características dos níveis de capacide no CMMI
- características níveis de maturidade
- relacione elementos da estrutura usada para descrever cada processo no CMMI

descreva as abordagens e informe quando são recomendáveis
- contínua (continous) no CMMI
- estágios (staged) no CMMI

<br>

- classes de processos no Modelo de Referência MPS para Software (MR-MPS-SW)
- processos no MR-MPS-SW
- níveis de maturidade no MR-MPS-SW

descreva classes de manutenção
- "reparo"
- "adaptação"
- "adição"

<br>

- métricas para avaliar facilidade de manutenção
- leis de evolução de Lehman

descreva atividades do processo denominado
- evolução de software
- reengenharia de software
- refatoração de software
- reúso de software

- uma técnica de refatoração de software
- componente de software (+ exemplo)
- modelo de componente de software (+ exemplo)
- defina Engenharia de Software Baseada em Componentes e liste características

# Dúvidas

atividades e fase de evolução de produto necessariamente precedem seu lançamento? \
classe de manutenção "adição" é de aperfeiçoamento? ou caracteriza um tipo de evolução? \
o que caracteriza componente de software e qual seu nível de granularidade, em geral? \
componentes são pensados exclusivamente na lógica de CBSE/CBD
