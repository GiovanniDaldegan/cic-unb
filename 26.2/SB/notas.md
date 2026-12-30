Software Básico

<!-- 
#TODO: contextualização do software básico, mudança de BIOS para firmware
-->
# Introdução

Software Básico/Softwate de Sistema é o conjunto de programas necessários para operar e controlar o hardware de um computador, além de providenciar uma plataforma para execução de aplicações.

exemplos:
- Sistema Operacinal, que administra programas e hardware
- BIOS (Basic Input/Output System) testa e inicia os componentes de hardware do sistema. Chama  carregador do OS e implementa uma interface entre ele e o hardware (incluindo periféricos)
- bootloader que carrega o OS
- *drivers* específicos de hardware (HD, drivers usb, GPU, etc.). Converte instruções gerais de I/O do sistemas para mensagems adequadas para o dispositivo alvo
- *firmware* em computadores e embarcados (nesse segundo, é o software que controla o sistema)

![intro_software_basico](media/intro_software_basico.png)

algumas classes de software de sistema:
- *Assembler*/Montador converte instruções em assembly para linguagem de máquina
- *Loader*/Carregador carrega o programa a ser executado em memória
- *Linker*/Ligador combina múltiplos arquivos objeto e resolve as referências entre eles
- Ferramentas de Desenvolvimento, como Compiladores e Debuggers
- Utilitários como desfragmentador de disco e *system restore* (alguns não consideram software de sistema)

## Estrutura de memória

a memória principal de um computador é organizada em endereços, cada um possuindo a mesma capacidade de armazenamento. na maioria das arquiteturas (depende da CPU) os endereços possuem 8 bits / 1 byte

considerando uma arquitetura Von Neumman, os programas ativos também devem ser carregados em memória

![intro_memoria](media/intro_memoria.png)


## CPU e Código de Máquina

a Arquitetura de um processador indica qual é a linguagem de máquina que ele reconhece para operar. a ISA (*Instruction Set Architecture*) é o conjunto de instruções que um processador implementa, um modelo abstrado que representa a interface da CPU, definindo como o software opera o hardware

a Organização de um processador é a implementação do processador, visando realizar as operações da ISA (estrutura física, conexões, unidades de memória, controladores, interfaces com hardware externo, etc.)

![intro_organizacao](media/intro_organizacao.png)

<br>

as instruções de código/linguagem de máquina são números binários codificados com:
- *opcode* e demais códigos: valores que identificam a operação a ser realizada
- argumentos: registradores a ser lidos/escritos ou valores (imediatos ou endereços), que serão utilizados na operação
- *flags* e outros valores: informações adicionais da instrução (prefixos em x86-64, )

![intro_instrucao](media/intro_instrucao.png)

<br>

a CPU lê uma instrução por vez e a executa. ela precisa dos seguintes componentes para isso:

- ***Program Counter*/Contador de Programa (PC)**: registrador que indica a posição na memória da próxima instrução

- **Decodificador de Instrução**: identifica o significado de uma instrução em linguagem de máquina

- **Barramento de Dados**: canal de comunicação entre memória e CPU para dados e instruções

- **Registradores**: existem 2 tipos

  - os de uso geral (General Purpose Registers) são utilizados na maioria das operações, com propósito genérico (guardam resultados de operação, endereços da memória de dados, etc.). são plenamente acessíveis pelo programa

  - os de uso específico (Special-Purpose / Dedicated Registers) são reservados para funções de controle do processador (controle de fluxo,  pilha de dados, controle e status, etc.). podem ser de uso estritamente automático pela CPU; dependem da arquitetura e organização
  
- **Unidade Lógica e Aritmética (ALU)**: realiza as operações lógicas e aritméticas 

## Baixo vs. Alto Nível

![intro_nivel_abstracao](media/intro_nivel_abstracao.png)


# Tradução

## Interpretador

facilitam debugging, permitindo monitoramento em alto nível

facilitam a portabilidade do programa para sistemas. foco na compatibilidade da execução da linguagem intermediária (rotinas pré-compiladas)

![traducao_interpretacao](media/traducao_interpretacao.png)

## Compilador

- análise sintática
- alocação estática
- ligação estática
- otimização de código

> [!note] obs:
> um compilador pode tanto gerar um programa diretamente em linguagem de máquina quanto traduzir para um programa em assembly e chamar um montador para gerar o programa em linguagem de máquina

# Fases de compilação

estrutura de um tradutor:
- Análise
  - Analisador Léxico
  - Analisador Sintático
  - Analisador Semântico

- Síntese
  - Geração de código intermediário
  - Otimização de código
  - Geração de código objeto

![compilacao_abstracao](media/compilacao_abstracao.png)

![compilacao_fases](media/compilacao_fases.png)


![compilacao_fases_traducao](media/compilacao_fases_traducao.png)

![compilacao_estrutura_tradutor](media/compilacao_estrutura_tradutor.png)

Etapa de **análise**: decompõe o programa fonte e cira uma representação intermediária estruturada \
Etapa de **síntese**: constrói o programa objeto a partir da representação intermediária

token: unidade básica de informação para uma linguagem de programação \
ex: literal, função, operador, pontuação, palavra reservada, termo


| Fase                               | Causas de erro                                        |
| ---------------------------------- | ----------------------------------------------------- |
| Análise Léxica                     | impossível converter para tokens, erros de escrita    |
| Análise Sintática                  | erros de sintaxe (estrutura)                          |
| Análise Semântica                  | erros entre comandos/instruções (lógica, mal-tipagem) |
| Gerador de Código Intermediário    | a                                                     |
| Otimizador de Código Intermediário | a                                                     |
| Gerador de Código Executável       | a                                                     |


## Análise

### Análise Léxica (Scanner)

geralmente, subrotina do Parser para identificar novos tokens

identificar caracteres e agrupar em tokens (e ignorar comentários)
- palavras reservadas
- constantes/literais
- identificadores

construção da tabela de símbolos e cadeia de tokens

![compilacao_scanner_parser](media/compilacao_scanner_parser.png)

### Análise Sintática (Parser)

realizar varredura (parsing) na cadeia de tokens pra checar compatibilidade da estrutura gramatical do programa com as regras da linguagem
- reconhecer comandos e estruturas da linguagem
- construção de representação em Árvore de Derivação/Sintaxe
- em geral, aplicar desugaring


![compilacao_arvore_sintatica](media/compilacao_arvore_sintatica.png)

### Análise Semântica

verificações
- tipagem
- fluxo de controle
- unicidade da declaração de variáveis

produz:
- "conversões automáticas" de tipos (cast char/int, castings com warning)
- recebe a árvore de derivação e produz uma árvore anotada/semanticamente correta

## Síntese

### Geração de código intermediário

geralmente, são usados: código de três endereços e notação pósfixa (notação polonesa invertida)

#### Código de três endereços

linguagem independente de arquitetura em que toda expressão acessa no máximo 3 endereços (variáveis, operações, expressões)

dispõe de instruções:
- atribuição simples\
    `x := y`
- operações unárias e binárias\
    `x := y op z`, `x := op y`
- pulos condicionais e incondicionais\
    `goto _L`\
    `if x op y goto _L`

a implementação do código deve ser uma tabela com 3 colunas (desconsiderando o endereço da instrução)

para as operações abaixo, poderíamos ter a tabela:\
`a = b + c * d;`

tabela 1:1

| instr | operação | arg1 | arg2 | resultado |
| ----- | -------- | ---- | ---- | --------- |
| 1     | *        | c    | d    | _t1       |
| 2     | +        | b    | _t1  | a         |

tabela em código de três endereços

| instr | operação | arg1 | arg2 |
| ----- | -------- | ---- | ---- |
| 1     | *        | c    | d    |
| 2     | +        | b    | (1)  |

podemos omitir a coluna de resultados, pois o armazenamento e referenciação do resultado de cada instrução é responsabilidade do compilador. a instrução 2 utiliza o resultado (1) da instrução 1

#### Notação pósfixa

como é mais fácil implementar em hardware uma memória de pilha que uma memória de livre acesso de endereço, naturalmente a notação pósfixa permite implementações mais simples de hardware (e de alguma forma deve otimizar a execução)

![sintese_notacao_posfixa](media/sintese_notacao_posfixa.png)

#### Otimizações simples

obs: no início do desenvolvimento dos compiladores, não era possível otimizar qualquer programa para qualquer plataforma: a otimização era necessariamente ligada à arquitetura de um hardware específico, sendo necessário conhecer a implementação alvo para fazer qualquer otimização interna do código

1. garantir que duas expressões não fazem exatamente a mesma coisa\
    duas expressões não devem usar o mesmo operador sobre os mesmos argumentos (obedecendo restrições e exceções do hardware considerado)

2. garantir que, em todo loop, não haja instruções que independem do loop\
    essas instruções independentes são apenas executadas várias vezes e produzem o mesmo resultado, pois independe de qual iteração do loop ela é executada

    então podemos executá-las antes do loop

# Montador

## Assembly inventado

![maquina_instrucoes](media/maquina_instrucoes.png)

> [!note] obs: 
> `COPY` é a única instrução que não se implementa em assembly real, pois acessa dois endereços de memória ao mesmo tempo. na prática, é uma instrução de `load` lendo da memória e outra de `store` escrevendo na memória

![maquina_diretivas_0](media/maquina_diretivas_0.png)

nosso montador deve gerar um código (intermediário ou objeto) para nosso assembly inventado, realizando as tarefas:
- tradução de pseudo-instruções para opcodes e expansão de macros
- reserva espaço para dados
- resolver referências a endereços de memória no programa
- registrar informações para a ligação do programa
  - tabela de definições: símbolos externos utilizados no programa
  - tabela de uso: símbolos exportados e atributos

para isso, o montador deve percorrer o código fonte linha a linha para gerar o binário correspondente. é possível fazer isso em duas passagens ou uma única

hoje em dia, em geral, os compiladores usam apenas o algoritmo de duas passagens (a diferença de tempo costuma ser imperceptível para o usuário e deve adiantar processos de otimização)

*forward reference problem*: como resolver o endereço de um rótulo usado numa instrução sem ter chegado na definição do rótulo ainda?

## Algoritmo de duas passagens (two-pass assembler)

um símbolo é um rótulo ou nome de uma variável declarada

primeira passagem: identifica símbolos, rótulos, etc. e os armazena numa tabela de símbolos (TS)

segunda passagem: determina os endereços dos símbolos e gera código de máquina a partir da tabela

vamos utilizar:
- contador de linhas \
    indica linha do código fonte que está sendo analisada (para relatar erros)
- contador de posições \
    indica posição de memória no código a ser gerado
- tabela de símbolos (TS) \
    acumula todos os símbolos definidos e seus atributos
- tabela de diretivas \
    guarda definições de rotina de todas diretivas da linguagem

passos da 1ª passsagem:
1. obtém e decodifica linha do fonte, separando rótulo, operação, operandos, comentários
2. caso tenha rótulo: indica erro se já está definido; adiciona na TS caso não esteja definido
3. se operação estiver na tabela de instruções:
   1. atualizar contador de posição (+= tamanho da instrução atual)
4. senão, se operação estiver na tabela de diretivas:
   1. chama subrotina da diretiva
   2. atualiza contador de posição para o valor retornado pela subrotina
5. senão: erro de operação não identificada
6. atualizar o contador de linha (+= 1)

passos da 2ª passagem:
1. obtém e decodifica uma linha do fonte
2. para cada operando que é símbolo:
   1. se não estiver na TS: erro símbolo indefinido
3. procura operação na tabela de instruções:
   1. atualiza contador de posição (+= tamanho da instrução)
   2. se número e tipo dos operandos estão corretos: gera código objeto da instrução
   3. caso contrário: erro, operando inválido
4. senão:
   1. se estiver na tabela de diretivas:
      1. chama subrotina da diretiva
      2. atualiza contador de posulão para o valor retornado pela subrotina
   2. senão: erro, operação desconhecida
5. atualiza contador de linha (+= 1)

![montador_two_pass_diagr](media/montador_two_pass_diagr.png)

![montador_geracao_codigo](media/montador_two_pass_geracao.png)

> [!note] obs:
> um program sempre vai começar em alguma posição específica da memória, então, o contador de posição do programa sempre vai iniciar no início da seção de memória reservada pra ele
>
> porém, podemos indicar as posições do código que contêm endereços (**informação de relocação**) e passar a tarefa de indicar o início correto do programa para o **carregador**, deixando em função do ponto de carga (relocação do programa)

vantagens:
- mais simples
- se todos os símbolos de uma instrução já estiverem definidos, seu código de máquina é gerado diretamente

desvantagens:
- toma mais tempo para leitura

## Algoritmo de passagem única

na passagem única, o montador insere um símbolo não definidos na tabela de símbolos, mas também guarda na tabela uma **flag** indicando se está **definido ou não** e um ponteiro para uma lista de endereços que referenciam esse símbolo (**lista de pendências**)

assim, para cada símbolo identificado:
- se não estiver na TS:
  - se for rótulo: adiciona na TS como definido e insere seu valor
  - se for referência: adiciona na TS como não definido e insere posição na lista de pendências
- se estiver na TS:
  - se está definido: insere seu valor no código gerado
  - senão: insere a posição atual na lista de pendências

ao final da passagem, o montador confere se todos os símbolos foram definidos. se sim, insere o valor de cada rótulo nas posições indicadas na sua respectiva lista de pendências; caso contrário, erro de símbolo não definido

![montador_one_pass_diagr0.png](media/montador_one_pass_diagr0.png)

![montador_one_pass_diagr1.png](media/montador_one_pass_diagr1.png)

![montador_one_pass_diagr2.png](media/montador_one_pass_diagr2.png)

![montador_one_pass_diagr3.png](media/montador_one_pass_diagr3.png)

![montador_tabela_simb.png](media/montador_one_pass_geracao.png)

vantages:
- economiza em uma leitura completa do código fonte

desvantages:
- mais complexo
- gasta mais memória (flags, listas encadeadas)

## Algoritmo de indexação (no próprio código)


## Diretivas

diretivas são subrotinas para o montador executar. pode haver diretivas para qualquer passagem de um montador

passagem 0 ou passagem de pré-processamento: consideração de todas as diretivas de pré-processamento

- `SPACE (X)`: reserva o próximo endereço (opcionalmente, +X endereços seguintes a ele) 
- `+X`: soma um valor X ao endereço logo antes
- `ORG X`: define a posição do contador para as instruções a seguir \
  exemplo: definir segmento de texto e dados fixamente

  ```
  ORG 0
  <instruções>

  ORG 32768
  <variáveis>
  ```

- `[SIMB] EQU X` ("equate"): cria um sinônimo para um símbolo, todas suas ocorrências do sinônimo são substituídas pelo símbolo
- `IF [FLAG]` (*conditional assembly*): determina se **uma** instrução do código deve ser montada ou ignorada a partir do valor de uma flag
  ```
  <FLAG> EQU 1  # definição
  . . .

  IF <FLAG>
  JMP XXX     # se <FLAG> não é satisfeita, descarta a linha seguinte
  ```

## MACROs

associam nomes a trechos de código. toda vez que o nome é referenciado no código, o montador deve substituí-lo pelo trecho de código definido. permite a definição de parâmetros e passagem de argumentos

traz um **custo maior de memória** do que chamar uma subrotina, mas costuma ser **mais rápido do que realizar essa chamada** (jump para a subrotina), executar esse código e retornar para o código principal (sem contar com a chance de empilhamento de dados em memória e desempilhamento ao final da subrotina, transferência de execução)

exemplo de definição de MACRO:

```
SWAP:   MACRO           # diretiva de definição de macro
        COPY A, TEMP
        COPY B, A
        COPY TEMP, B
        ENDMACRO        # diretiva de finalização de macro
```

como é meio inútil ter apenas macros com endereços fixos, as macros podem ser parametrizadas

```
SWAP:   MACRO &A, &B, &T    # vamos utilizar & pra denotar parâmetros
        COPY &A, &T
        COPY &B, &A
        COPY &T, &B
        ENDMACRO
```

Macro Name Table (MNT): contém linhas com os nomes de todas macros utilizadas e, opcionalmente
  - o número de argumentos que a macro usa
  - uma referência à linha em que a definição da macro se inicia na MDT
  - referência à última linha da definição da macro (desnecessário se a definição na MDT tem uma diretiva terminal de macro)

Macro Definition Table (MDT): guarda todas as definições das macros do programa

```
MNT                   |   MDT
linha 1: SWAP 3 25    |   linha 25: COPY #1, #3
                      |             COPY #2, #1
                      |             COPY #3, #2
                      |             ENDMACRO
```

os fluxogramas abaixo representam o pré-processamento considerando macros. pra adicionar os 

![montador_proc_macro0](media/montador_proc_macro0.png)

![montador_proc_macro1](media/montador_proc_macro1.png)

obs: no último passo do fluxograma acima partindo de 3, 

> [!note] observações:
> - tecnicamente, macros também são consideradas no pré-processamento. porém, como as passagens 0, 1 e 2 (a depender do montador) são sequenciais, é possível embutir a expansão de macros na passagem única ou na primeira das passagens (pelo que entendi do q o Bruno falou, é mais uma escolha de design, não é necessariamente mais ou menos otimizado)
> 
> - tipicamente, processadores exigem que macros sejam definidas antes de suas chamadas, permitindo que o processador de macros as expanda em uma única passagem pelo programa

## Fases de compilação do montador

toda linha do assembly inventado tem a estrutura:\
`<rótulo> : <operação> <operandos>; <comentário>`

considerando o algoritmo de duas passagens:
- a passagem 1 é mais próxima da fase de análise, identificando tokens e coletando símbolos do programa
- a passagem 2 é mais próxima da síntese, gerando um código intermediário/objeto correspondente ao fonte

## Acesso a memória (tabelas)

a maior parte do tempo gasto na montagem do programa é o acesso à memória (tabelas de instruções, diretivas e símbolos)

![montador_traducao](media/montador_traducao.png)

para otimizar esse acesso, precisamos ordernar esses recursos em estruturas de dados adequadas para busca rápida

- lista encadeada: \
  busca sequencial. tempo $\mathcal{O}(N)$; memória $\mathcal{O}(N)$\
  bastante simples, porém muito lento

- árvore binária: \
  busca binária. tempo $\mathcal{O}(\log_2(N))$; memória $\mathcal{O}(N)$ \
  ganho considerável de desempenho, mas **exige que a árvore esteja ordenada**

  | algoritmo      | caso médio         | pior caso                  |
  | -------------- | ------------------ | -------------------------- |
  | selection sort | $\mathcal{O}(N^2)$ | $\mathcal{O}(N^2)$         |
  | quick sort     | $\mathcal{O}(N^2)$ | $\mathcal{O}(N \log_2(N))$ |

- hash table: \
  busca por função hash. tempo $\mathcal{O}(1)$; memória $\mathcal{O}(1)$\
  ótimo para o desempenho, mas complexo (exige a estrutura de hash table, uma função de hash com controle de colisões)

  a função de hash recebe a chave (nome na tabela), gera um número e opera módulo nele (resultado idealmente único), retornando o endereço correspondente na tabela de hash. caso haja colisão de endereços, é formado uma lista encadeada dos resultados das chaves que colidem

  idealmente, a função é boa o suficiente pra distribuir os dados uniformemente e as listas possuem praticamente o mesmo tamanho

  ![montador_hash_table](media/montador_hash_table.png)

  por exemplo, numa tabela de hash de macros, usamos o nome da macro como chave da função

## Código relocável

para programas maiores, por conveniência, podemos montá-los e armazená-los em partes, para que sejam ligadas posteriormente, antes da execução

após a montagem, podemos indicar quais valores (endereços) são absolutos e quais são relativos (referenciam posições que relativas ao início do programa, em geral rótulos). no código, um valor relativo pode ser $x$, mas no momento que o programa for carregado a partir do endereço $y$, deve passar a apontar para o endereço $x+y$

isso é útil tanto para o ligador quanto para o carregador. essa informação fica em um cabeçalho do código objeto

abaixo, os valores com sufixo `a` são absolutos e com `r` são relativos (devem ser somados ao endereço inicial do programa)

![carregador_valor_abs_rel0](media/carregador_valor_abs_rel0.png)

![carregador_valor_abs_rel1](media/carregador_valor_abs_rel1.png)


## Montagem e Ligação

um programa pode ser dividido em módulos (seja por organização, separação de rotinas independentes, etc.), que podem ser ligados posteriormente

um montador completo permite montar vários módulos separadamente, gerando um arquivo objeto para cada código fonte. assim, para permitir a integração entre módulos, é possível que cada um exporte e importe símbolos para uso compartilhado.

cross-reference / referência cruzada: referência a uma declaração (rótulo) presente em outro módulo

![ligador_modulo_carga](media/ligador_modulo_carga.png)

a tarefa de um ligador é:
- juntar vários arquivos objetos em um único executável
- resolver referências cruzadas entre objetos


![ligador_biblioteca](media/ligador_biblioteca.png)


## Resolução de símbolos externos

**Tabela de uso**: indicam símbolos externos usados no módulo; contém:
- nome do símbolo
- endereços que o referenciam

**Tabela de definição**: indica símbolos públicos e seus atributos (fração da TS); contém:
- nome do símbolo
- endereço de sua declaração
- flag externo/público

<!-- #TODO: regras de atualizações das tabelas -->

### Primeira passagem

todo novo símbolo externo é inserido na TS inicialmente com valor "zero absoluto"

todo novo símbolo público é inserido na tabela de definições inicialmente com valor zero e flag "externo"

ao fim da primeira passagemm, copia os valores da TS para a tabela de definições

### Segunda passagem

toda referênica a símbolo externo é registrada na tabela de uso. é anotado nome e posição com referência externa (endereço) que deve ser resolvida na ligação


### Diretivas

| diretiva | descrição                                  | ação                                             |
| -------- | ------------------------------------------ | ------------------------------------------------ |
| `EXTERN` | indica símbolo externo utilizado no módulo | insere rótulo na TS com valor "zero absoluto"    |
| `PUBLIC` | declara símbolo exportado pelo módulo      | insere símbolo na tabela de definições sem valor |
| `BEGIN`  | define o início de módulo                  |                                                  |
| `END`    | define fim de módulo                       |                                                  |



### Exemplo de módulos
```
; Código fonte do módulo A:
; <endereço relativo pós-montagem> <rótulo>: <instrução> <operadores>

00  MOD_A:  BEGIN
00  Y:      EXTERN          ; cabeçalho de símbolos
00  MOD_B:  EXTERN
00          PUBLIC  VAL
00          PUBLIC  L1      ; fim do cabeçalho
00          INPUT   Y
02          LOAD    VAL
04          ADD     Y
06          STORE   Y + 2
08          JMPP    MOD_B
0A  L1:     STOP
0B  VAL:    CONST 5
0D          END
0D
```
```
; Código fonte do módulo B:

00  MOD_B:  BEGIN
00  VAL:    EXTERN
00  L1:     EXTERN
00          PUBLIC Y
00          PUBLIC MOD_B
00          OUTPUT Y
02          OUTPUT VAL
04          OUTPUT Y + 2
06          JMP L1
08  Y:      SPACE 3
0B          END
0B
```

![montagem_ligacao_mod_A_TS](media/montagem_ligacao_mod_A_TS.png)

![montagem_ligacao_mod_A_tab_def_uso](media/montagem_ligacao_mod_A_tab_def_uso.png)

![montagem_ligacao_mod_B](media/montagem_ligacao_mod_B.png)

> [!warning] atenção:
> quando o ligador deve resolver uma referência cruzada a um símbolo de outro módulo (externo), ele não substitui o valor do símbolo nos endereços marcados, ele **soma** seu valor aos endereços que o referenciam no código objeto. por exemplo, pra resolver a referência `Y + 2`, com `Y` sendo externo, ele deve primeiro guardar 2 como valor temporário, para então obter o endereço de Y pós ligação, soma Y ao valor temporário guardado

resultado final dos códigos objetos montados:

![montagem_ligacao_mod_A_B_objetos](media/montagem_ligacao_mod_A_B_objetos.png)

> [!note] obs:
> nessa aborgadem clássica de geração de códigos objetos, cada um tem sua tabela de uso e definições. também é possível gerar uma tabela única para vários módulos (por exemplo a tabela completa de uma biblioteca), mas quando um deles for ligado, vai tomar o espaço da tabela geral de todos os outros módulos agrupados com ele em memória RAM (entendi isso)


# Ligador

na hora de ligar módulos, o produto final será um módulo carga (hoje, batizado como "executável") com a sequência de todos os códigos objetos ligados. em geral, é necessário que o **primeiro trecho seja a rotina *main***, para que o programa possa ser executado a partir do seu início em memória

assim, o ligador deve calcular, para cada módulo alinhado em sequência, um **fator de correção** de seus endereços, para que suas referências a endereços considerem o deslocamento do endereço de início do seu respectivo módulo na sequência

no final do processo de ligação, deve somar o fator de correção a **todos os endereços relativos não alterados nas etapas anteriores** de montagem e ligação (assim que entendi)

além disso, é criada a **tabela global de definições**, que resolve todas as referências cruzadas durante a ligação

> [!note] obs:
> poderíamos criar um código objeto com toda a tabela de símbolos (públicos e externos), não apenas a tabela de definição. isso ofereceria uma versão do programa em "modo debug", pois podemos consultar todas os símbolos e valores durante execução de forma centralizada (é o que entendi), mas toma mais espaço em memória

## Algoritmo

<!-- #TODO: descrever algoritmo de resolução de símbolos externos -->


1. alinha códigos objetos
2. monta tabela com fatores de correção
3. monta tabela global de definições (considerando fator de correção)
4. para cada objeto:
   1. corrige referências registradas na tabela de uso usando a tabela global de definições
   2. corrige endereços das instruções com fator de correção
   3. corrige endereços relativos com fator de correção
5. gera código executável

<br>

exemplo da ligação de módulos A e B:

![montagem_ligacao_fator_correção](media/montagem_ligacao_fator_correção.png)

![montagem_ligacao_ref_cruzadas](media/montagem_ligacao_ref_cruzadas.png)

![montagem_ligacao_enderecos_relativos](media/montagem_ligacao_enderecos_relativos.png)

![montagem_ligacao_end_rel_carregador](media/montagem_ligacao_end_rel_carregador.png)

> [!note] obs:
> mesmo após a ligação, o módulo carga tem endereços relativos ao início do programa - devem ser resolvidos pelo carregador


# Carregador

um carregador faz a leitura do código executável em disco e o prepara para execução em memória

temos
- Bootstrap Loader (boot loader): armazenado em ROM/memória não volátil \
  é a BIOS ou firmware. carrega o carregador de sistema operacional, apenas arquivos de tamanho fixo

- Absolute Loader: carrega executáveis apenas em posições definidas da memória \
  carrega o SO em memória RAM

- Relocating Loader: pode carregar executável em qualquer posição da memória \
  implementado em SOs

- Linking Loader: liga e carrega programa a bibliotecas dinâmicas

tarefas do carregador:
- verifica se programa a ser executado existe
- lê o arquivo executável e obtém a quantidade de segmentos de memória necessários para execução
- solicita alocação dos segmentos necessários
- copia o código para a memória
- iniciar variáveis designadas
- 

<!-- ## Progressão do software básico e memória secundária -->

## Bootstrap Loader (boot loader)

armazenado em memória ROM

## BIOS (Basic Input/Output System)

drive A: disquete 5 1/4 polegadas \
drive B: disquete 3 1/2 polegadas \
drive C: HD, e acabou a primeira unidade de memória reconhecida pelo sistema é a C

> [!note] curiosidades:
> disquetes são muito frágeis e sensíveis a interferência eletromagnética. os de 5 1/4" tinham 160 kB. os de 3 1/2" tinham 724 B.
>
> https://pt.wikipedia.org/wiki/Disquete
>
> como produzir um disco magnético de uma face ou dupla-face os discos magnéticos dos disquetes 3 1/2 passaram a ser sempre produzidos como dupla face, 

## UEFI (Unified Extensible Firmware Interface)

primária: registradores, RAM, cache \
secundária: HD, flash drive, qualquer memória manualmente conectada \
terciária: drive conectado por algum sistema automatizado

sequencia de boot do Linux

<br>

![carregador_seq_boot](media/carregador_seq_boot.png)

estrutura do MBR

![carregador_hd_layout_1](media/carregador_hd_layout_1.png)


até hoje, os unidades de memória secundárias simulam a organização de um disco magnético, com setores de 512 ou 1024 B

HD: são vários discos magnetizados, de forma que a leitura nos discos é feita nas mesmas regiões de todos os discos simultaneamente, formando uma **coluna**

![carregador_hd_layout_2](media/carregador_hd_layout_2.png)

~20ms de deslocamento de um segmento a outro na mesma "angulação" do disco \
~1024 RPM \
todos setores têm a mesma capacidade de memória, para que sempre gire na mesma velocidade. se não tivesse capacidade uniforme por setor, teria que acelerar para a leitura de dados próximos do centro e 

MBR é caregado no setor 0 (absoluto)

no MBR, apenas uma partição podia ser a partição extendida (pode conter outras subpartições lógicas), e toda partição poderia ter até 2 TB

com a necessidade de partições maiores que 2 TB (entre outras necessidades), o MBR foi deixado de lado para utilização do GPT. assim, com o abandono do MBR, se abandona também o POST e a BIOS, fazendo surgir a pilha de firmware, novos bootloaders e organização de memória e partições pelo GPT

porém, ainda se usa convenções do MBR para os estágios iniciais do booting (só em modo legacy ?)

## GUID Partition Table (GPT)


## Carregador absoluto

imagem de memória: cópia exata do sistema para a memória RAM

## Carregador relocador

modifica os endereços relativos de um módulo carga


para não precisar incluir bibliotecas usadas por vários programas diferentes em todos seus módulos carga, gastanto bastante espaço em memória secundária (custando mais tempo para carregar todos os programas) e em memória primária (desperdiçando memória RAM*), podemos deixar pra ligar essas bibliotecas apenas quando carregadas (apenas quando necessário)

> [!note] obs*:
> ainda não sei se DLLs economizam memória primária, talvez elas sejam incluídas em cada programa carregado na RAM, tecnicamente ocupando o mesmo espaço
>
> não sei se chega a ser um problema semelhante com o de funções inline: é igualmente rápido um programa que precisa acessar uma definição de biblioteca na sua respectiva memória reservada em comparação com um que acessa outra região da memória reservada para uma DLL? \
> talvez seja um tradeoff semelhante, custo de tempo e custo de memória
>
> esse possível custo de tempo talvez seja irrevelante em SSDs, já que acessar memória não é um processo mecânico

é possível montar um módulo carga sem ligar as bibliotecas, apenas ligar 

biblioteca dinâmica/compartilhada (Dynamic-Link Library, DLL) p

# Bibliotecas

Estáticas

Dinâmicas


Carregamento estático vs dinâmico \
Ligação estática vs dinâmica (mediante chamada a elemento de biblioteca em execução)

(dynamic linking) vários programas compartilham a mesma cópia de sub-rotina de biblioteca \
vantagem em custo de memória, desvantagem em tempo de execução \
facilita manutenção

em C há bibliotecas e funções dedicadas para a ligação dinâmica: `dlfcn.h` \
para executar uma chamada para ligação dinâmica, em C, fazemos:

1. interrompemos o programa para referenciar a biblioteca \
   usamos `lib_handle = dlopen(path, RTLD_LAZY)` para guardar um ponteiro para a biblioteca

2. interrompemos o programa para referenciar a função a ser chamada \
   usamos `fn = dlsym(lib_handle, func_name)` para guardar um ponteiro para a função \
   ponteiro `fn` deve ser declarado de acordo com a função a ser chamada: deve ser de mesmo tipo e indicar os parâmetros exigidos pela função \
   `tipo_retornado (*fn)(tipo_arg1, tipo_arg2)`

3. chamamos a função pelo seu ponteiro \
   `(*fn)(&arg1, &arg2, ...);`

4. liberamos o ponteiro da biblioteca \
   `dlclose(lib_handle)`


# IA-32

utilizaremos
- compiladro **nasm** (originalmente, proprietário da Intel)
- ligador **ld**

compilação: `nasm -f elf -o hello.o hello.asm`
- `-f elf` determina que o objeto deve ser elf de 32b (*executable and linkable format*) (tem elf64)
- `-hello.o` indica o nome do arquivo objeto de saída
- `-hello.asm` indica o arquivo fonte

ligação: `ld -o hello hello.o` \
se o OS Linux é nativo de 64 bits, a ligação deve ser: \
`ld -m elf i386 -o hello hello.o`

execução: `./hello`


## Estrutura de um programa NASM

```
;brief title of program file name
;       Objectives:
;       Inputs:
;       Outputs:

; declarações de dados com valor inicial declarado no programa
section .data
        (initialized data go here)

section .bss
        (uninitialized data go here)

; dados inicializados como zero
section .text
        (Directives and Instructions go here)
```


## Família de processadores IA-32

Intel nasceu de uma incubadora de empresas de uma universidade americana

| Processador     | Ano  | tam. word | memória | frequência | obs                                                                                  |
| --------------- | ---- | --------- | ------- | ---------- | ------------------------------------------------------------------------------------ |
| Intel 4004      | 1971 | 4 bits    | 640 B   | 740 kHz    | ainda não comercial, projeto de aprendizado                                          |
| Intel 8008      | 1972 | 8 bits    | 16 kB   | 800 kHz    |                                                                                      |
| Intel 8086      | 1978 | 16 bits   | 1 MB    | 10 MHz     | o nome 86 é porque é arq. 16-bit mas mantém retro-compatibilidade com 8008, de 8-bit |
| Intel 80286     | 1982 | 16 bits   | 16 MB   | 12.5 MHz   | PC extendido para 20 bits permitiu mem maior                                         |
| Intel 80386(DX) | 1985 | 32 bits   | 4 Gb    |            | introduz MMU                                                                         |
| Intel 80486(DX) | 1989 | 32 bits   | 4 Gb    |            | configurável para 100% ou 80% da vel. (queimava, surgiu a ideia de cooler)           |

com o fracasso nas vendas do Intel 80486 (queimava se deixasse no clock máximo), fizeram um re-branding dos próximos processadores para Pentium (depois da 4a geração, veio a 5a). vieram Pentium (1993), Pentium II, Pentium III, Pentium 4, Pentium M, Celeron, Core, Core2 (introduziram multicore), etc.

também vinha a AMD como concorrente:
- AMD IA-32 Processors: \
  K5,K6,Duron, Athlon, Athlon XP
- AMD AMD64 Processors: trouxe uma nova arquitetura de 64b, extendendo o 80386 \
  Sempron, Athlon 64, Athlon 64 X2, Phenom, Turion, Phenom II, Athlon II, Opteron.

a Intel decide desenvolver uma nova arquitetura de 64 bits, abandonando a cadeia de retro-compatibilidade com o Intel 8008. surge o IA-64, com processadores Itanium \
porém, foi uma nova catástrofe, pois empresas de software, como a Microsoft, não quiseram fazer o mesmo esforço e reprogramar tudo para a nova arquitetura e, eventualmente, jogar fora os produtos antigos

no fim das contas, o Itanium continuou como um dos processadores mais rápidos existentes. ele ainda é usado em roteadores, por performance


## Sintaxe

NASM antes era proprietário da Intel, então surgiu o AT&T, que compilava o mesmo binário, apenas com sintaxe diferente

<!--
os americanos amam o "x"

intel ->  AT&T
10d       0d10
10h       0x10

christmas vira xstmas
jogos 4x: Explore, Expand, Exploit, Exterminate
pq não 4e???
-->

| Descrição            | Intel Syntax                | AT&T Syntax                      |
| -------------------- | --------------------------- | -------------------------------- |
| instrução            | `Instr. dest, src`          | `Instr. src, dest`               |
| exemplo              | `mov eax, [ecx]`            | `mov (%ecx), %eax`               |
| registrador          | eax                         | %eax                             |
| imediato             | 1                           | $1                               |
| decimal              | 10d / 10                    | 0d10 / 10                        |
| hexadecimal          | 10h                         | 0x10                             |
| endereço byte (8b)   | **byte ptr**                | **movb** (operando byte)         |
| endereço word (16b)  | **word ptr**                | **movw** (operando word)         |
| endereço dword (32b) | **dword ptr**               | **movl** (operando long)         |
| endereçamento        | [reg]                       | (reg)                            |
| endereç. completo    | `[base+index*scale+offset]` | `offset(base,index,scale)`       |
| exemplo              | `mov eax,[ebx+ecx*4h-20h]`  | `subl -0x20(%ebx,%eax,0x4),%eax` |
| comentário           | iniciado com ";"            | iniciado com "#"                 |

> [!note]
> obs: `scale` pode ser 1 (byte), 2 (word), 4 (dword) ou 8 (qword)

Trecho em sintaxe Intel
```s
mov     eax, 1
mov     ebx, 0ffh
int     80h
mov     al, bl
mov     ax, bx
mov     eax, ebx
mov     eax, dword ptr [ebx]
```

Trecho em sintaxe AT&T
```s
movl    $1, %eax
movl    $0x0ff, %ebx
int     $0x80
movb    %bl, %al
movw    %bx, %ax
movl    %ebx, %eax
movl    (%ebx), %eax
```


### ISA

movimentação de dados:

![ia-32_isa_00](media/ia-32_isa_00_mov_int.png)


gerenciamento da pilha de dados:

![ia-32_isa_01_stack](media/ia-32_isa_01_stack.png)


operações bit-wise e comparação:

![ia-32_isa_02_bit-wise](media/ia-32_isa_02_bit-wise.png)


aritmética inteira:

![ia-32_isa_03_add_sub](media/ia-32_isa_03_add_sub.png)

![ia-32_isa_04_mul_div](media/ia-32_isa_04_mul_div.png)


saltos e controle:

saltos são tomados com base no valor de EAX \
instruções de loop são saltos condicionais com base em CX

![ia-32_isa_05_jump](media/ia-32_isa_05_jump.png)

![ia-32_isa_06_loop](media/ia-32_isa_06_loop.png)


movimentação de dados em ponto flutuante:

![ia-32_isa_07_mov_fp](media/ia-32_isa_07_mov_fp.png)


aritmética de ponto flutuante:

![ia-32_isa_08_fp_aritm](media/ia-32_isa_08_fp_aritm.png)

![ia-32_isa_09_fp_cmp](media/ia-32_isa_09_fp_cmp.png)


interrupções do Linux:
1. salvam o estado atual da CPU (regs) e para a tarefa atual
2. chamam uma subrotina específica (às vezes consultando um vetor ou hash table)
3. seguem uma lista de prioridades de interrupção (caso mais de uma ocorra concomitantemente)

tipos de interrupção:
- hardware interno: evento na execução do programa
- hardware externo: evento de um controlador de dispositivos externos
- software: evento produzido por programa por instrução `int`

![ia-32_isa_10_interrup](media/ia-32_isa_10_interrup.png)


chamadas sistema Linux:

interrupção de software para chamar uma subrotina do kernel \
realizada com `int 80h`

argumentos:
- EAX: identificador da chamada de sistema
- EBX, ECX, EDX, ESI, EDI: demais argumentos

![ia-32_isa_11_syscalls](media/ia-32_isa_11_syscalls.png)


### Controle de fluxo

em assembly, o controle é feito por checagens (`TEST` e `CMP`) e saltos condicionais

carregamos os valores a serem considerados nos registradores e realizamos a operação que produz o resultado para a decisão de controle (operações lógico-aritméticas, frequentemente `CMP` para subtraír valores, mas pode ser uma operação bit-wise)

instruções:
- `TEST`: and bit-wise de 2 operandos; `op1 & op2`

- `CMP`: sub de 2 operandos, desconsiderando o resultado; `op2 - op1`

- saltos condicionais: utilizam as flags para decidir tomar ou não um salto
  
  ![ia-32_jumps_cond_testes](media/ia-32_jumps_cond_testes.png)

- loops: utilizam CX e ECX como contador para um laço, decrementando 1 a cada iteração (não alteram flags)

  ![ia-32_loop_instrucoes](media/ia-32_loop_instrucoes.png)


#### Estrutura condicional IF-ELSE

1. são realizadas as operaçãos para avaliação da expressão condicional
2. é feito o teste para decidir qual decisão tomar
   1. é feito um salto considerando um dos casos verdadeiro ou falso \
      após o salto e a computação correspondente, o programa terminou o caso \
      possivelmente, deve haver mais um salto para que o fluxo inclua apenas o caso considerado

   2. caso o salto não seja tomado, geralmente o outro caso já segue o salto
      as próximas instruções correspondem ao outro caso \
      em geral, o "bloco" é terminado com um salto, novamente para incluar apenas o caso considerado

para implementar um **bloco else if**, a exceção da condição terá uma nova comparação como um if; essa estrutura pode ser repetida/encadeada, checando uma nova condição para cada caso

um bloco `switch` é implementado com blocos if + else if encadeados

exemplo de tradução C &rarr; IA-32 de estrutura if-else aninhada:

```c
/* ... */
char str[] = "10";

if (str[0] == '0') {
  if (str[1] == '0')
    printf("Zero");
  else
    printf("Um");
}
else /* str[0] == '1' */
{
  if (str[1] == '0')
    printf("Dois");
  else
    printf("Tres");
}
```

```s
%include "io.mac"
.DATA
msg: db 'Please enter binary number: ',0
msg0: db 'Zero!',0
msg1: db 'Um!',0
msg2: db 'Dois',0
msg3: db 'Tres',0

.UDATA
number resb 3                       ; reserva 3B

.CODE
        .STARTUP
        PutStr msg
        GetStr number,3
        cmp BYTE [number],30h
        jne doistres                ; [number] != 0 (ou != 0x30 = 30h)
        cmp BYTE [number+1],30h
        jne um                      ; [number+1] != 0
zero:
        PutStr msg0
        jmp Fim                     ; finaliza, Zero!
um:
        PutStr msg1
        jmp Fim                     ; finaliza, Um!
doistres:
        cmp BYTE [number+1],30h
        jne tres                    ; [number+1] != 0
dois:
        PutStr msg2
        jmp Fim                     ; finaliza, Dois
tres:
        PutStr msg3                 ; finaliza, Tres

Fim:    .EXIT
```

#### Estrutura de laços

é escrita o código de iteração do laço e, a cada fim de iteração, é testado se o laço deve ser terminado ou repetido

isso pode ser feito com
1. um contador, uma comparação com `CMP` e um salto
2. ou uma instrução de loop, que já usa ECX como contador (decrementando a cada iteração) e testa se valor resultante é 0 (ou combinando com comparações com a flag de subtração resultante em zero: ZF = 1, ZF = 0)

a estrutura de um bloco `while` basta checar a condição considerada. ele tem
1. uma label que marca o início do bloco interno
2. uma comparação que retorna para o início do bloco caso a condição seja satisfeita

já um bloco `for` precisa de:
1. atribuição inicial do bloco (inicialização)
2. uma label que marca o início do bloco interno
3. uma atribuição ao fim de cada iteração
4. uma comparação que retorna para o início do bloco

exemplo de laço `for` aninhado:

```c
main() {
  int i, j;
  for (i = 0; i < 4; i++)
    for (j = 0; j < 2; j++)
      printf("i: %d j: %d\n" , i, j);
}
```

```s
%include "io.mac"

.DATA
i db 0                        ; inicialzação
MAXI equ 4
MAXJ equ 2

.UDATA
j resb 1

.CODE
.STARTUP
lpi:                          ; bloco interno do for principal
        mov BYTE [j],0        ; inicialização do for secundário

lpj:                          ; bloco interno do for secundário
        PutInt [i]
        PutCh 0x20
        PutInt [j]
        PutCh 0xA
        inc BYTE [j]          ; atribuição do secundário
        cmp BYTE [j],MAXJ
        jb lpj                ; checagem do secundário

        inc BYTE [i]          ; atribuição do principal
        cmp BYTE [i],MAXI
        jb lpi                ; checagem do principal
.EXIT
```


#### Comandos break e continue

`break`: salta para o código seguinte da estrutura de laço (e `switch` no C) \
`continue`: realiza a atribuição da iteração e salta para o início do bloco

<!-- detalhes das instruções de salto -->


## Layout de memória em linux

![linux_memory_layout.png](media/linux_memory_layout.png)

![linux_memory_layout_init](media/linux_memory_layout_init.png)

Text \
Initialized Data Segment (.data) \
Uninitialized Data Segment (.bss) \
Stack \
Heap \
Shared/Dynamic Libraries

![linux_stack](media/linux_stack.png)

variáveis globais são carregadas no segmento de dados, os demais dados são empilhados na pilha do programa

as bibliotecas dinâmicas/compartilhadas são alocadas entre duas estruturas heap

Doug Lea introduziu o dlmalloc (Doug Lea's Mallloc), alocador de memória de propósito geral, que inspirou o ptmalloc usado na biblioteca GNU C

## Modelo Computacional IA-32

![ia-32_espaço_de_enderecamento](media/ia-32_espaço_de_enderecamento.png)

### Registradores

![ia-32_regs](media/ia-32_regs.png)

| regs | alias | nome                | função                                                        |
| ---- | ----- | ------------------- | ------------------------------------------------------------- |
| EAX  | GPR0  | accumulator         | acumulador, operandos e resultados de multiplicação e divisão |
| ECX  | GPR1  | count               | contador de laços (contadores não deveriam ir na pilha)       |
| EDX  | GPR2  | data                | operandos e resultados de mult. e divisão                     |
| EBX  | GPR3  | base                | endereço base da estrutura de dados                           |
| ESP  | GPR4  | stack pointer       | topo da pilha de dados                                        |
| EBP  | GPR5  | base pointer        | base da pilha de dados                                        |
| ESI  | GPR6  | source index        | ponteiro para fonte de uma cópia (string)                     |
| EDI  | GPR7  | data index          | ponteiro para destino de uma cópia (string)                   |
| EIP  |       | instruction pointer | ponteiro para próxima instrução                               |

o prefixo `E` (como em `ESP`) é de *Extended*, pois todos registradores são versões extendidas dos registradores do Intel 80286 (16 bits compatível com 8 bits)

#### Registradores de dados e ponteiros

os registradores `EAX`, `ECX`, `EDX` e `EBX` (registradores de dados) são projetados pra manter retro-compatibilidade com a arquitetura 8086, que por sua vez é compatível com a arquitetura de 8 bits (8008). por exemplo, `EAX` engloba um registrador `AX` de 16b (menos significativos), que por sua vez pode ser dividido em duas metades `AH` e `AL` (*high* e *low*)

o sufixo `X` é um *placeholder* pra representar tanto `H` quanto `L`

Fonte: https://keleshev.com/eax-x86-register-meaning-and-history/

![ia-32_regs_x](media/ia-32_regs_x.png)

![ia-32_regs_pointers](media/ia-32_regs_pointers.png)

registradores de segmento

| regs       | nome                | função                                             |
| ---------- | ------------------- | -------------------------------------------------- |
| CS         | code segment        | ponteiro do segmento de código atual               |
| SS         | stack segment       | ponteiro do segmento de pilha atual                |
| DS         | data segment        | ponteiro para o segmento de dados atual            |
| ES, FS, GS | extra data segments | adicionais para segmentos distantes (vídeo por ex) |

#### Registradores de segmento (protegidos)

![ia-32_regs_segmento](media/ia-32_regs_segmento.png)

#### Registradores de flags (read only)

status flags (**stat**): relacionadas a operações aritméticas \
control flags (**ctrl**): mudam o comportamento do processador em determinadas instruções (std, cld) \
system flags (**sys**): acessadas exclusivamente pelo kernel


![ia-32_regs_flags](media/ia-32_regs_flags.png)

![ia-32_regs_eflags](media/ia-32_regs_eflags.png)

#### Registradores de ponto flutuante

formato Extended Precision do x86, de 80 bits.
- 1 bit de sinal
- 15 bits de expoente (mesmo alcance de precisão quádrupla do IEE-754, de 128 bits) e 
- 64 bits de mantissa/fração (com o detalhe de que o bit mais significativo é a parte inteira em base 2)

![ia-32_regs_extended_precision_format](media/ia-32_regs_extended_precision_format.png)

somente acessado como pilha (não diretamente) (imagino que tem uma pilha de ponto flutuante que indica qual registrador tá no topo, aí o programador escolhe se "empilha" um novo registrador ou se "desempilha" o atual)

Fonte: https://en.wikipedia.org/wiki/Extended_precision#x86_extended-precision_format

![ia-32_regs_flutuante](media/ia-32_regs_flutuante.png)

#### Registrador STW

Status Word Register: flags de operações de ponto flutuante

![ia-32_regs_stw](media/ia-32_regs_stw.png)


### Formato das instruções

![ia-32_instruction_format](media/ia-32_instruction_format.png)

as instruções têm tamanho variável (com trechos variáveis), entre 1 a 12 bytes \
apenas o opcode sempre está presente

além do opcode, operandos e demais elemntos da instrução, ela pode incluir prefixos (máximo 4). eles dizem respeito a trechos da instrução: operandos e acesso à memória

#### Prefixos

em geral, são utilizados pra garantir a adaptação do código fonte com a arquitetura do processador. são 4 prefixos e uma instrução pode conter de 0 até 4 deles, cada um tomando 1 B


#### Opcode

opcode de 1 a 3 B. também relacionado os 3 últimos bits de R/M (do trecho seguinte "ModR/M")

XX/Y, Y entre 0 e 7 -> opcode 5A/5


#### ModR/M

- Mod = **00** \
  primeiro operando é o número de registrador \
  segundo operando é endereço de memória salvo em registrador: Memory[R/M]

- Mod = **01** \
  mesmos operandos de 00, com deslocamento de 8 bits: Memory[displacement + R/M]

- Mod = **10** \
  mesmo que 01, mas com deslocamento de 32 bits

- Mod = **11** \
  ambos os operandos são números de registrador


#### SIB

ocupa 1 byte

**Scale** (passo) \
**Index** (núm. do registrador como contador) \
**Base** (núm. do registrador com endereço base)

endereço: $\text{reg[Base]} + \text{reg[Index]} ∗ 2^\text{scale}$

exemplo: `[EAX + ECX * y]`, com y de 1 a 8 (de byte a qword) \
1 (B), 2 (w), 4 (dw), 8 (qw)


#### Displacement

endereço de deslocamento (1, 2 ou 4 bytes), caso o deslocamento seja fixo / não esteja em registrador


#### Imediato

valor numérico de uso genérico dentro na prória instrução (1, 2 ou 4 bytes) \
a arquitetura Intel é **little-endian**, então 5 em 4 bytes hexadecimais é `05 00 00 00`, não `00 00 00 05` (big-endian)

formatação de de `0x12345678` de acordo com endiannes

![ia-32_endianess](media/ia-32_endianess.png)


### Tipos de instução

Operações de Memória
- Movimentação de Dados
- Gerenciamento de Pilha

Operações lógico-aritméticas
- Operações bit-wise
- Aritmética inteira
- Aritmética de ponto flutuante
- Operações de teste (usados no controle de fluxo)

Controle de Fluxo
- Laços
- Pulos (incondicionais ou condicionais com testes em flags)

<br>

algumas instruções:

`lea` (Load Effective Address) é como o `&` do C, pega uma "variável" e guarda seu endereço no registrador

`movz` move um dado e sobrescreve o resto por 0 \
`movsz` move um dado e extende o sinal

`cbw`, converte byte para word, al -> ax \
`cwd`, converte word pra dword, ax -> dx, ax \
`cdq`, eax -> edx, eax \
`cdqe` ax -> eax (exclusivo da arquitetura 64, em q ax tem 32b e eax, 64b)

`mul` e `div` utilizam registradores "superiores em dimensão"

pra evitar **hazards de overflow**, `mul` guarda um resultado com uma multiplicação de 8b usando al, o resultado será de 16b em ax; outra de 16b usando ax, será de 32b em dx e ax, etc.

para dividir por um valor de 8b, divide o ax de 16b pelo valor de 8b; para um valor de 16b, vai dividir o dx e ax pelo valor de 16b; e assim segue. por isso, **é necessário sobrescrever todo o registrador que será dividido** pelo quociente: se o registrador ax tem 0xA204 e divido por 0x02, o resultado não será 0x02 / 0x02, será 0xA204 / 0x02

otimização aritmética \
a *8 = a << 3 - a

`mul` e `div` apenas são usados quando ambos operandos são variáveis/não constantes. se um deles for constante numérica, o compilador vai converter para operações de shift e soma/subtração

![ia-32_comparacao_div_shift](media/ia-32_comparacao_div_shift.png)


## Procedimentos e funções

em assembly, função é um modelo de chamada de procedimento

TOS (Top Of Stack) é endereçado por [SS:ESP]

execução de `call`
- empilha o valor de PC (que sempre aponta para a próxima instrução) \
  `sub ESP, 4` \
  `mov [SS:ESP], EIP`:
- pula pro início do procedimento (por deslocamento relativo) \
  `add EIP, <displacement>`

execução de `ret X`
- restaura o endereço de retorno de PC \
  `mov EIP, [SS:ESP]`
- desempilha o PC antigo (endereço de retorno) \
  `add ESP, 4`
- desempilha X endereços

> [!warning]
> ao fim de um procedimento, ESP **DEVE** apontar para o endereço de retorno

![ia-32_procedimento_chamada](media/ia-32_procedimento_chamada.png)

## Pilha

podemos passar argumentos por
- registradores: mais rápido, no máximo 6 em IA-32, não há garantia de preservação dos dados
- pilha: ilimitado, mais lento (RAM), protegido pelos padrões de chamada de função

`SS` é o registrador do segmento de pilha. idealmente, `SS` < `ESP` <= `EBP` \
`EBP` guarda o offset da base da pilha (*Stack-Frame Pointer*); frame da pilha começa em `SS` + `EBP` \
`ESP` guarda o offset do topo da pilha; frame da pilha termina em `SS` + `ESP`

![ia-32_stack_structure](media/ia-32_stack_structure.png)

pilha de programa tem início no valor do registrador `SS` e registrador `EBP` indica o *offset* para a pilha atual (EBP "cresce pra baixo", quanto mais negativo, maior a pilha)

**stack underflow**: desempilhar com pilha vazia; realizar operação que resulte em ESP > EBP (topo está acima da base) \
**stack overflow**: empilhar com pilha cheia

<br>

limite de segmento de pilha: 8MB (**não reservado**, apenas o máximo) \
o sistema verifica se $\text{EBP} - \text{ESP} < 8 * 10^6$. é bastante e deve ser suficiente, considerando que estruturas são armazenadas em heap

![ia-32_kernel_segment_size](media/ia-32_kernel_segment_size.png)

**dúvida**: como impedimos que um novo segmento de pilha ocupe o espaço que, posteriormente, a pilha mais antiga vai tentar ocupar?

![ia-32_pilha_push](media/ia-32_pilha_push.png)
![ia-32_pilha_push_pop](media/ia-32_pilha_push_pop.png)

![ia-32_stack_operations](media/ia-32_stack_operations.png)

<br>

pra passar argumentos pela pilha, é necessário apenas dar `push` deles todos e chamar o procedimento \
o procedimento deve **endereçar argumentos de acordo com `EBP`**

exemplo de chamada passando argumentos:

```s
%include "io.mac"

.DATA
prompt_msg1 db "Please input the first number: ",0
prompt_msg2 db "Please input the second number: ",0
sum_msg db "The sum is ",0

.UDATA
number1 resw 1
number2 resw 1
result  resw 1

.CODE
        .STARTUP
        PutStr prompt_msg1
        GetInt number1
        PutStr prompt_msg2
        GetInt number2
        push WORD [numberl]
        push WORD [number2]
        call sum
        PutStr sum_msg
        PutInt [result]
        nwln
done:
        .EXIT
sum:
        push EBP ; save EBP value
        mov EBP,ESP ; copy TOS into EBP
        push AX
        mov AX,[EBP+10] ;sum = first number
        add AX,[EBP+8] ;sum = sum+second number
        mov [result],AX
        pop AX
        pop EBP
        ret 4
```

![ia-32_procedimento_exemplo1](media/ia-32_procedimento_exemplo1.png)


para chamar um procedimento
- todos os argumentos devem ser empilhados
- EIP será empilhado
- chamada é feita

para iniciar um procedimento
- empilhar EBP
- EBP recebe ESP (inicia pilha do procedimento vazia, EBP = ESP)
- iniciar variáveis locais

para terminar um procedimento
- desempilhar todas variáveis locais (descarte)
- ESP recebe EBP
- desempilhar e restaurar EBP (restaura pilha anterior)


### Retornar valor pela pilha

1. empilha lixo (subtrai ESP sem `push` ou um `push` com valor qualquer)
2. procedimento escreve valores de retorno naquele endereço
3. ao retornar, chamador usa os valores


### Variáveis locais

variáveis locais são dados alocados no frame da "pilha atual"

curiosidade: variáveis estáticas contém o mesmo valor em todas as chamadas do seu escopo. no fim das contas, são variáveis globais que sempre são empilhadas com o valor salvo ao iniciar uma nova pilha que corresponda ao escopo da variável

![ia-32_procedimento_escopo](media/ia-32_procedimento_escopo.png)

`enter X, Y` e `leave` são usadas para iniciar e remover variáveis locais ao início e fim do procedimento, respectivamente \
elas definem o frame de um procedimento (o que pode ser feito com as instruções equivalentes abaixo)

`enter X, Y`
- empilha X endereços
- permite o acesso a Y escopos anteriores ao procedimento \
  variáveis de outros frames são acessíveis pelo procedimento (âncoras de variáveis locais  ??) \
  utilizado apenas por desenvolvedores para debug de sistema \
  se for 2, o procedimento tem acesso a variáveis locais do frame atual, o do seu chamador e do chamador de seu chamador

`leave`
- desempilha os X endereços do frame

```s
enter 8, 0
; cria um FRAME simples de pilha
; 8 endereços para variáveis locais
; 0 escopos anteriores, só tem acesso a esse frame

; o mesmo que enter 8, 0
push  EBP
mov   EBP, ESP
sub   ESP, 8

leave
; apaga o FRAME da pilha

; o mesmo que leave
add   EBSP, 8
mov   ESP, EBP
pop   EBP
```

> [!note]
> curiosidade: \
> o stack frame é compatível com regras típicas de linguagens estruturadas em blocos (aninhamento de procedimentos,) \
> `enter` aloca armazenamento dinâmico/variáveis automáticas na chamada do procedimento. o primeiro parâmetro é o número de variáveis; o segundo é o nível de aninhamento léxico do procedimento (de 0 a 31) \
>
> "The lexical nesting level determines the number of stack frame pointers to copy into the new stack frame from the preceding frame. A stack frame pointer is a doubleword used to access the variables of a procedure."
> 
> fonte: Intel® 64 and IA-32 Architectures Software Developer’s Manual - Combined Volumes: 1, 2A, 2B, 2C, 2D, 3A, 3B, 3C, 3D, and 4

exemplo de procedimento de fibonacci até o valor inserido:

```s
; procfib.asm
%include "io.mac"

.DATA
prompt_msg  db "Please input a positive number (>1): ",0
output_msg1 db "The largest Fibonacci number less than "
            db "or equal to ",0
output_msg2 db " is ",0

.CODE
        .STARTUP
        PutStr prompt_msg ; request input number
        GetLInt EDX ; EDX = input number
        call fibonacci
        PutStr output_msg1 ; print Fibonacci number
        PutLInt EDX
        PutStr output_msg2
        PutLInt EAX
        nwln
done:
        .EXIT

;-----------------------------------------------------------
;Procedure fibonacci receives an integer in EDX and computes
;the largest Fibonacci number that is less than the input
;number. The Fibonacci number is returned in EAX.
;-----------------------------------------------------------
%define FIB_LO dword [EBP-4]
%define FIB_HI dword [EBP-8]
fibonacci:
        enter 8,0 ; space for two local variables
        push EBX
        ; FIB_LO maintains the smaller of the last two Fibonacci
        ; numbers computed; FIB_HI maintains the larger one.
        mov FIB_LO,1 ; initialize FIB_LO and FIB_HI to
        mov FIB_HI,1 ; first two Fibonacci numbers
fib_loop:
        mov EAX,FIB_HI ; compute next Fibonacci number
        mov EBX,FIB_LO
        add EBX,EAX
        mov FIB_LO,EAX
        mov FIB_HI,EBX
        cmp EBX,EDX ; compare with input number in EDX
        jle fib_loop ; if not greater, find next number
        ; EAX contains the required Fibonacci number
        pop EBX
        leave ; clears local variable space
        ret
```

![ia-32_procedimento_fib](media/ia-32_procedimento_fib.png)

<!--
#TODO: descrever os cabeçalhos de código objeto e módulo carga
cabeçalho do programa
- indicação de quais endereços do programa são relativos
- tabela de definições 
-->
