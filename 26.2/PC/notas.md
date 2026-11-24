CIC0202 - Programação Concorrente

programas sequenciais são previsíveis. é sempre possível esperar um mesmo resultado a cada execução

programas concorrentes podem bem mais difíceis de prever a cada execução:
- threads podem ser criadas em qualquer ordem
- o escalonamento do SO é imprevisível, pois há outros programas sendo executados e preocupações em consideração
- a depender do compilador e processador, um programa pode ter diferentes tempos de execução e instruções (consequentemente, diferentes contagens de instrução)

assim, erros e execuções particulares podem ser bem difíceis de reproduzir

# Processos


Analogia de preparação de bolos

| factual           | analogia           |
| ----------------- | ------------------ |
| programa          | receita            |
| dados de entrada  | ingredientes       |
| processador       | cozinheiro         |
| processo          | preparação um bolo |
| pilha de execução | linha de produção  |

considerando um SO de core único que administra múltiplos processos concorrentes:
- o processador executa, de fato, um processo por vez
- cada processo tem uma seção da memória reservada, contendo uma pilha de execução com seus contextos de procedimentos (variáveis e argumentos, endereços de retorno )

CPU e threads virtuais: um mesmo processador pode executar apenas uma instrução (atender apenas um processo) por vez, mas ele pode chavear entre processos, alternando entre threads virtuais (pseudoparalelismo, multiprogramação)

![media/proc_multiprogramacao_0](media/proc_multiprogramacao_0.png)

> [!note] observação:
> mesmo que seja uma organização pipeline, cada estágio do pipeline é dedicado a apenas 1 instrução

**espera ocupada**: uma thread travada por uma asserção, só avança caso ela seja satisfeita, **gastando recursos** de acesso à memória e avaliação de expressões enquanto **espera**

recursos de um processo
- memória: seção armazenando instruções e dados
- CPU: janela de disposição da CPU para o processo
- dispositivos: comunicação de I/O com periféricos ou memórias externas
- arquivos

um processo é formado por 3 elementos básicos:

- contexto de hardware

  conteúdo de registradores (PC, SP, ...), alternados na **troca de contexto** entre processos

  ![proc_troca_contexto](media/proc_troca_contexto.png)

- contexto de software
  - identificação \
    **PID** (Process Identification)

    **UID** (User Identification)

  - quota \
    limites de reserva de recursos

  - privilégios \
    relativos a SO e a outros processos

- espaço de endereçamento \
  espaço de memória onde o programa é armazenado e o o espaço para seus dados

  ![proc_espaco_enderecamento](media/proc_espaco_enderecamento.png)


<br>

criação de processo
- eventos de inicalização
  - inicialização de sistema

  - chamada de sistema (de um processo) para criação de um processo filho \
    ex: chamada `fork` em UNIX, copiando o contexto de execução do pai para o filho

  - requisição do usuário para criação de processo

  - início de tarefa em lote \
    em computadores de grande porte

saídas de processo
- voluntária
  - normal, sem erro
  - exceção, com erro
- involuntária
  - erro fatal
  - cancelamento por outro processo \
    ex: chamada `kill` no UNIX

tipos de processo (de acordo com seu processamento):
- CPU-bound \
  passa maior parte do tempo utilizando o processador
- I/O-bound \
  passa maior parte do tempo realizando operações de I/O

  ![proc_cpu_io_bound](media/proc_cpu_io_bound.png)

tipos de processo quanto comunicação
- independente
  não pode afetar ou ser afetado pelos processos em execução
- cooperativos \
  pode afetar ou ser afetado por outros, compartilhando arquivos, variáveis, etc.

  precisam de Interprocess Communication (IPC) que permita troca de dados
  - memória compartilhada: é delimitada uma área de acesso comum aos processos em comunicação
  - memória distribuída: a comunicação é feita por mensagens

estado de processo (atividade atual), segundo Tanenbaum, podem ser:
- em execução: sendo atentido pela CPU
- pronto: aguardando execução
- bloqueado (em lock): ocioso, esperando ocorrência de evento externo (não compete pela CPU)

![proc_estado](media/proc_estado.png)


## Implementação e gerenciamento

o gerenciamento de processos é implementado por uma **tabela de processos**, com campos para:
- gerência de processos
- gerência de memória
- gerência de arquivos

![proc_tabela](media/proc_tabela.png)


```c
fork();
```

Exemplo de uso de `fork` (um processo criando outros processos)
```
# execução x
proc 0
pid 478090
pai 477976          (terminal executando o programa)
valor 8

    proc 1
    pid 478093
    pai 478090
    valor 10

    proc 2
    pid 478091
    pai 478090
    valor 10

        proc 3
        pid 478092
        pai 478091
        valor 12

# execução y
proc 0
pid 478212
pai 477976          (terminal executando o programa)
valor 8


    proc 1
    pid 478214
    pai 478212
    valor 10

    proc 2
    pid 478213
    pai 2420        (proc 0 terminou antes de proc 2 executar, deixando-o órfão)
    valor 10

        proc 3
        pid 478215
        pai 478213
        valor 12
```

## Multiprogramação

otimiza o compartilhamento da CPU entre processos que costumeiramente tem tempos de espera, favorecendo também a rotatividade de programas

![proc_multiprogramacao_1](media/proc_multiprogramacao_1.png)

## Escalonamento de processos

a política de escalonamento varia de acordo com o propósito do SO, considerando
- prioridade

isso é implementado por uma heap de prioridade (à esquerda, os ids de processos de maior prioridade, à direita, os de menor). eventualmente, processos não prioritários aumentam de prioridade, pra que não sejam prejudicados ou nunca executem (starvation)

## Threads

threads são vantajosas pois compartilham memória de processo e agrupa recursos (espaço de endereçamento, arquivos abertos, etc.). porém, cada uma precisa do próprio PC, registradores, pilha, etc.

teoricamente, a sincronização de threads é semelhante à de processos: usamos locks, filas (heap de prioridade?), etc.

podemos ter processo 1:1 thread ou processo 1:n thread

por exemplo, em um servidor, podemos ter uma thread despachante que recebe dados pela rede e delega tarefas a outras threads operárias. caso uma thread operária precise acessar uma página na memória (não RAM), ela fica bloqueada esperando a transferênica da página pra RAM; nesse meio tempo, se chegar alguma nova requisição, a thread despachante pode alocar outra thread livre pra atendê-la

### Implementação

#### Threads no espaço de usuário

o núcleo (espaço de núcleo) tem apenas uma tabela de processos, os quais inicia e termina. cada processo pode ter uma tabela de threads (espaço de usuário)

problema: o SO não vê a nível de thread, então é possível ter o cenário em que um processo tem 3 threads e uma delas quer ler a memória; assim, o SO bloqueia o processo todo até que os dados requisitados estejam disponíveis, parando a execução

#### Threads no espaço de núcleo (kernel)

o núcleo controla tanto os processos quanto as threads diretamente, adicionando uma tabela de threads em espaço de núcleo, permitindo bloquear threads de um mesmo processo individualmente

desvantagem: o gerenciamento de threads é muito mais lento e custoso. processos precisam requisitar a criação de qualquer thread para o SO, que gasta muito mais tempo chaveando e sincronizando threads, manipulando uma tabela enorme de threads (o que também uma nova camada de complexidade para a tarefa do escalonador de garantir que todos os processos sejam atendidos)

#### Implementação híbrida

é possível um processo ter sua própria tabela de threads em espaço de usuário ou utilizar o sistema de threads do SO, fica a cargo da aplicação

### Escalonamento

Escalonamento em bando: threads mutuamente dependentes podem ser escalonadas juntas, pra que uma passe à seguinte um dado computado ou o acesso a um recurso compartilhado

dúvidas
- pq pode ser necessário ter mais de uma thread de controle?
- qual a desvantagem de threads em espaço de núcleo? o processo pede a criação de uma thread pelo núcleo? isso e a tabela unificada de threads em espaço de núcleo atrasam o gerenciamento?
- é mais rápido criar threads do que atualizar a memória alocada pro processo? como o acesso à memória é escalonada e intermediada pelo SO, pode demorar mais?
- os slides no aprender3 tão desatualizados?

```c
void* pthread_func() {
  /* ... */
  pthread_self(); // referência à própria thread
  pthread_exit();
}

int main() {

  for (i = 0; i < N ; i++) {
    id = (int *) malloc(sizeof(int));
    *id = i;
    pthread_create(&a[i], NULL, pthread_func, (void *) (id));
  }
  // alocar mem pra id e passar (void*) (id) garante que cada thread terá um id alocado em memória corretamente alinhado com i
  // caso passemos i, várias threads terão o mesmo id registrado (antes de atualizar i, a thread salvou i como seu id? doidera)
  // talvez seja mais rápido registrar threads no processo do que atualizar a memória do processo (escalonada e intermediada pelo SO)
  // além disso, o escalonamento de processos pode interromper a execução da main, que ainda ia atualizar i, mas coloca as threads t0, t1 e t2 pra executar suas primeiras instruções, para depois a pthread main atualizar i

  pthread_join(id, NULL);
  // espera as threads criadas terminarem, pois senão a thread mãe termina e mata todas as filhas
}
```

fonte: [criar_threads.c](examples/criar_threads.c)

meus testes de 10 pthreads em WSL Ubuntu (com esse código acima do Adilio):

código original compilado: \
![thread_teste0](media/thread_teste0.png)

passando `i` como id das threads criadas, removendo `malloc()` para `int* id` e decrementando `c` em cada thread: \
![thread_teste1](media/thread_teste1.png)

passando `i` como id das threads criadas e decrementando c em cada thread (com `malloc()`, mas sem usar `int* id`): \
![thread_teste1](media/thread_teste2.png)

por algum motivo, as threads não repetem facilmente os ids passados incorretamente (passando a variável `int i` ao invés sem ser o `int* id` alocado). porém, `c` é sempre apresentado variando entre 7 e -1, ao invés de 9 a 0

talvez o WSL Ubuntu tenha alguma característica que acidentalmente sincroniza as threads. quando o prof testou, várias vezes havia 3 processos de id 0 e dois de id 2; quando outro colega testou, conseguiu todos as threads anunciando id 0


# Condição de corrida

há condição de corrida quando dois processos acessam dados compartilhados e o resultado final do processamento depende da ordem de execução deles

## Exclusão Mútua

garantir que não há dois ou mais processos competindo por recursos compartilhados. por exemplo, quando dados (necessariamente compartilhados) atualizados por dois processos na memória que precisam ser previsíveis e determinados em certo instante

## Região Crítica

parte do código em que é feito o acesso ao recurso compartilhado, ou seja, que pode levar a condições de corrida

se há duas threads que acessam uma mesma variável, os trechos que comandam esse acesso são regiões críticas "relacionadas". se uma thread está acessando uma região crítica e outra também tenta, essa segunda é bloqueada e só é liberada quando a primeira deixar a região crítica

![threads_regiao_critica](media/threads_regiao_critica.png)

## Soluções para condições de corrida

- dois ou mais processos não podem estar simultaneamente em regiões críticas correspondentes
- nenhuma consideração pode ser feita sobre a velocidade relativa dos processos ou número de processadores disponíveis
- nenhum processo fora de sua região crítica deve interferir na execução de outro processo
- nenhum processo deve ser obrigado a esperar indefinidamente para entrar na sua região crítica

# Locks (travas)

mecanismo de sincronização pra que a execução de processos/threads concorrentes seja equivalente à sua execução serial (equivalência serial)

duas threads distintas têm o mesmo efeito quando suas operações retornam os mesmos valores finais

quando um lock é fechado, apenas aquele processo/thread pode ser executado; todo processo/thread fica bloqueado e deve esperar o lock ser aberto

podemos controlar o acesso à região crítica com um contador compartilhado ou uma flag (0 ou 1) indicando se há processos/threads que a acessam (acessam suas correspondentes àreas críticas), o que gera uma condição de corrida por si só, exigindo um lock pra sincronizar esses acessos


locks implementados por software: causam espera ocupada \
locks implementados por SO + hardware: não há espera ocupada -> ? os processos são engatilhados eficientemente?

mutex, futex (fast mutex)

precisamos declarar um lock antes de utilizá-lo

```c
pthread_mutex_t lock_contador = PTHREAD_MUTEX_INITIALIZER;

// ...

void* pthread_func(void* arg) {
  // ativar lock
  pthread_mutex_lock(&lock_contador);

  // processamento com exclusividade dessa thread
  // ...

  // liberar lock
  pthread_mutex_unlock(&lock_contador);
}

```

## Problema dos Escritores e Leitores

a escrita de um dado exige exclusão mútua, pois o dado é inconsistente/incompleto durante a escrita (mas podemos ter várias leituras independentes e paralelas)

- em alguns casos, basta garantir a exclusividade de execução do escritor
- banco de dados: escrita e leitura com exclusão mútua - se alguém lê, não deve haver escrita
  solução: o primeiro leitor fecha o lock de escrita e o último abre

  porém, precisamos garantir uma sincronização dos leitores pra saber qual é o primeiro, qual o último: lock de leitores

fonte: [leitores_escritores_mutex.c](examples/leitores_escritores_mutex.c)

```c
pthread_mutex_t db_write = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t db_read = PTHREAD_MUTEX_INITIALIZER;
int reader_count = 0;

void* reader(void* arg) {
  int i = *((int *) arg);

  while (true)
    pthread_mutex_lock(&db_read);       // barra os demais leitores

      rc++;
      if (reader_count == 1)            // se for o primeiro leitor, fecha o lock de escritor
        pthread_mutex_lock(&db_write);  // se tiver escritor e &db_write estiver já fechado,
                                        // esse leitor fica bloqueado até o lock ser aberto

      pthread_mutex_unlock(&db_read);

      read_data_db(i);                  // leitura sem exclusão mútua entre leitores

      pthread_mutex_lock(&db_read);
        reader_count--;
        if (reader == 0)                // é o último leitor
          pthread_mutex_unlock(&db_read); // libera leitura às demais threads

    pthread_mutex_unlock(&db_write);

    use_data_read(i);
  }
}
```

problema: **starvation**, se tiver um alto fluxo de leitores, o lock de escritores pode nunca ser aberto \
solução: lock de leitores na escrita?, escalonamento de leitores e escritores? (talvez com uma política que favoreça levemente leitores)

tentativa 1: ecritores travam lock de leitores

pseudocódigo do fluxo das threads:
```
1. leitor:
  1.1 tranca pra leitores
  1.2 se for primeiro leitor: tranca pra escritores
  1.3 destranca pra leitores
  1.4 lê bd
  1.5 tranca pra leitores
  1.6 se for último leitor: destranca pra escritores
  1.7 destranca pra leitores

2. escritor:
  2.1 tranca pra leitores
  2.2 tranca pra escritores
  2.3 escreve
  2.4 destranca pra escritores
  2.5 destranca para leitores
```

nessa implementação ocorre deadlock! é possível que:
1. um leitor trave locks de leitores e escritores
2. um escritor fica bloqueado ao tentar travar lock de leitores, 
3. leitor destrava lock de leitores
4. escritor trava lock de leitores e fica travado pelo lock de escritores (indefinidamente)
5. leitor lê e fica bloqueado ao tentar travar lock de leitores (indefinidamente)

dúvida: quando uma thread quer abrir um lock aberto, fica bloqueada? provavelmente

solução correta: criar uma lock para turno

ao invés dos escritores travarem para leitores, eles travam a lock turno (garantem que é turno dos escritores) e travam lock de escritores (um por vez); e quando terminam, abrem a lock turno. quando o primeiro leitor quiser ler, trava lock turno (turno dos leitores), trava a lock de escritores (bloqueia escrita durante fluxo de leitores) síncronamente (lock de leitores, um por vez) e abre lock de escritores; o último leitor checa síncronamente se é o último e destrava a lock de escritores

pseudocódigo do fluxo das threads:
```
1. leitor:
  1.1 tranca turno
  1.2 tranca pra leitores
  1.3 se for priemiro leitor: tranca pra escritores
  1.4 destranca pra leitores
  1.5 destranca turno
  1.6 lê bd
  1.7 tranca pra leitores
  1.8 se for último leitor: destranca pra escritores
  1.9 destranca pra leitores

1. escritor:
  2.1 tranca turno
  2.2 tranca pra escritores
  2.3 escreve
  2.4 destranca pra escritores
  2.5 destranca turno
```

> [!note] observação:
> na execução de leitor, é possível destrancar turno logo depois de trancar, em 1.2. o que importa é que a thread de escritor possa garantir sua execução entre fluxos de leitores sem ter conflito de locks de sincronização entre leitores. escritor já não executa durante fluxo de leitores, e também leitores ficam bloqueados por lock de turno quando escritor tenta escrever


## Problema dos macacos

há duas rochas, A e B, separadas por um penhasco e ligadas por uma corda

há um grupo de macacos em cada rocha e cada um quer atravessar para o outro lado. não é possível dois macacos de lados diferentes atravessarem ao mesmo tempo, mas vários macacos de um mesmo lado podem atravessar a corda no mesmo sentido

implemente um sistema de locks que permita que os macacos de um mesmo lado atravessem em grupo, sem atravessar ao mesmo tempo que um macaco do outro lado e sem starvation (os grupos se revezam)

solução: [macacos_mutex.c](./exercices/macacos_mutex.c)

precisamos dos locks:
- lock_turno, pra garantir execução de uma thread/macaco - **evitar starvation**
- lock_corda, garantindo acesso exclusivo de um tipo de thread (grupo de macacos: macacoAB, macacoBA, gorilaAB, gorilaBA) - **área crítica de recurso compartilhado**
- lock_\<macaco\>, pra garantir sincronicidade do contador de cada tipo de macaco - **área crítica de variável compartilhada**

1. todo macaco tranca turno pra ter sua vez
2. todo início de fluxo de macaco tranca a corda, seja só um macaco/gorila ou um grupo de macacos
3. cada macaco que vai em grupo tranca as atualizações do seu respectivo contador de macacos


## Deadlocks

exercício com base em (questão duma prova 1 passada mas em pseudo-código): [leitores_escritores_deadlock.c](./examples/leitores_escritores_deadlock.c)

a) explique como é possível ocorrer um deadlock nessa solução

tabela de ações de leitores e escritores durante execução

| t     | L1                   | L2                | E1                  |
| ----- | -------------------- | ----------------- | ------------------- |
| 1     | linhas 7-12          |                   |                     |
|       | leitores = 1         |                   |                     |
|       | fechado: bd          |                   |                     |
| ----- | -------------------- | ----------------- | ------------------- |
| 2     | linha 13-14          | linha 7           |                     |
|       | fechado: mutex       | fechado: turno    |                     |
| ----- | -------------------- | ----------------- | ------------------- |
| 3     |                      | linha 8           | linhas 37-38        |
|       |                      | leitores = 2      | BLOQUEADO (turno)   |
| ----- | -------------------- | ----------------- | ------------------- |
| 4     | linha 15             |                   |                     |
|       | leitores             |                   |                     |
| ----- | -------------------- | ----------------- | ------------------- |
| 5     | linha 16-18          | linha 9-10        |                     |
|       | abrir: mutex         | BLOEQUEADO (bd)   |                     |
| ----- | -------------------- | ----------------- | ------------------- |
| 6     | linha 20,7;          |                   |                     |
|       | BLOEQUEADO (turno)   |                   |                     |

b) explique como é possível um escritor estar editanto o bd durante sua leitura

| t     | L1                  | L2              | E1                   |
| ----- | ------------------- | --------------- | -------------------- |
| 1     | linhas 7-12         |                 |                      |
|       | leitores = 1        |                 |                      |
|       | fechado: bd         |                 |                      |
| ----- | ------------------- | --------------- | -------------------- |
| 2     | linhas 13-14 (lê)   |                 |                      |
|       | fechado: mutex      |                 |                      |
| ----- | ------------------- | --------------- | -------------------- |
| 3     |                     | linhas 7-8,12   |                      |
|       |                     | leitores = 2    |                      |
|       |                     |                 |                      |
| 4     | linha 15,16-19      |                 |                      |
|       | leitores = 0        |                 |                      |
|       | aberto: bd          |                 |                      |
| ----- | ------------------- | --------------- | -------------------- |
| 5     |                     |                 | linha 37-39          |
|       |                     |                 | fechado: turno, bd   |
| ----- | ------------------- | --------------- | -------------------- |
| 6     |                     | linha 13 (lê)   | linha 40 (escreve)   |


# Variáveis condição

processos concorrentes interdependentes podem usar as primitivas "sleep" e "wakeup" para revezar seus papéis. em C, isso é feito usando as funções:

- `pthread_cond_wait(&cond, &lock)`: interrompe a execução da thread/processo até que receba um sinal pela condição `cond` e abre o `lock`; quando receber um sinal na condição, recebe novamente o `lock` para executar com exclusividade

- `pthread_cond_signal(&cond)`: alerta o primeiro processo que está esperando pela condição (política de escalonamento)

- `pthread_cond_broadcast(&cond)`: alerta todos os processos/threads que esperam pela condição

essas funções **devem ser executadas entre locks** (explicação abaixo)


> [!warning] atenção:
> `wait()` vai interromper a execução da thread/processo, mas eventualmente pode receber um sinal pela condição e voltar a executar. porém, há situações que o processo pode ser acordado mas não deveria continuar sua execução
> 
> na maioria dos casos, a **forma correta de utilizar** a função é encapsulá-la em um `while(expr)` com uma expressão apenas válida enquanto a execução não deve continuar, então o processo deve voltar a "dormir" somente enquanto a condição continuar válida
>
> então, `pthread_cond_wait()` é uma forma de interromper e tirar, temporariamente, o controle de um(a) processo/thread com base em alguma flag, que geralmente é algum valor que é compartilhado por outros processos (que vão atualizá-lo até que o primeiro possa continuar)

exemplo: produtores, consumidores e um buffer. um buffer tem N posições, os produtores devem escrever nele quando há espaço livre e consumidores devem ler dele quando há uma ou mais entradas

produtor: se tiver espaço, escreve e acorda consumidor; senão, dorme\
consumidor: se tiver entradas, consome e acorda produtor; senão, dorme

risco: é possível que um produtor/consumidor [1] **satisfaça a condição** para entrar em sleep, **mas ainda não executa sleep**, enquanto seu complementar [2] pode executar e tentar acordar [1], que não resulta em nada. como consequência, o awake é perdido e [1] entra em hibernação, até [2] preencher/consumir todo o buffer e entrar em hibernação também indefinidamente: deadlock

assim, lidar com variáveis condição produz regiões críticas, que devem ser resolvidas por exclusão mútua por locks

porém, é necessário que a thread, ao dormir, libere o lock correspondente à região crítica, para que seu complementar possa executar e, eventualmente, acordar a thread de volta

exemplo: [produtor_consumidor_condicao.c](./examples/produtor_consumidor_condicao.c)

## problema dos canibais

há N canibais e todos querem tomar ensopado de missionário, mas só podem comer se houver porções disponíveis. sempre que acabarem as porções, os canibais devem acordar o cozinheiro para cozinhar mais. quando ele termina de cozinhar, acorda todos os canibais. enquanto tiver porções, o cozinheiro dorme

os canibais fazem fila para pegar a porção, mas podem comer ao mesmo tempo

implementação: [problema dos canibais](exercises/canibais.c)

> [!note] observação:
> em alguns casos, é essencial utilizar `while` em regiões críticas controladas por variáveis condição
> 
> no caso do problema dos canibais, o cozinheiro pode acordar 10 canibais, mas só ter 8 porções. se os canibais tiverem um `if(porcoes <= 0) {..._wait(&rango_pronto, ...) }` pra dormir esperando por comida, todos serão acordados pelo `broadcast` do cozinheiro e vão comer mesmo que agora seja `porcoes <= 0`, e teremos `porcoes == -2`

> [!warning] dúvida:
> porque apenas com `while` os canibais não se repetem? por que com `if` eles acabam estragando o controle da região crítica, permitindo `porcoes < 0`? não era pra isso ser impedido pelo lock comum entre threads de canibais?

com while:\
![cond_canibais_while](media/cond_canibais_while.png)

com if:\
![cond_canibais_if](media/cond_canibais_if.png)

# Locks recursivos

imagine que queremos fazer um programa com várias funções diferentes que compartilham um mesmo lock, e ainda que algumas dessas funções possam chamar umas às outras. isso vai gerar um conflito: uma função pode fechar um lock, chamar outra que quer acessar um lock e ambas ficam presas num **deadlock da mesma thread!**

para resolver isso, podemos criar um controle de um lock utilizando:
- uma variável condição para alternar a posse do lock pelas threads
- um contador indicando em quantas camadas recursivas ele está sendo utilizado
  - `== 0`: está aberto
  - `>= 1`: está sendo usado em tantas camadas **na mesma thread**
- um lock para gerenciar o acesso ao lock recursivo
- e um dado de `pthread_t` pra indicar qual thread tá com o lock

assim, teremos funções próprias para travar e liberar locks recursivos:

lock:
1. tenta pegar o lock (`pthread_mutex_lock`)
2. checa se a flag do lock está ativa
   1. se estiver inativa: \
      ativa a flag e atualiza o valor `pthread_t` pra indicar qual thread pegou o lock
   2. se estiver ativa:
      1. se a thread em posse do lock é a mesma que quer pegá-lo: \
        soma 1 no contador (+1 camada)
      1. se a thread não é a mesma que está em posse dele: \
        espera a variável condição
3. libera o lock

unlock:
1. tenta pegar o lock
2. **[identificação de erro]** \
    retorna erro e libera o lock caso: [ou]
    - o lock já esteja livre
    - o lock tenha sido travado por outra thread
3. subtrai 1 do contador (-1 camada)
4. caso contador valha 0, acorda a próxima thread pela variável condição (`pthread_cond_signal`)

<br>

implementação:

```c
// estrutura de controle do lock recursivo
typedef struct {
  pthread_t thr;
  cond_t cond;
  mutex_t lock;
  int c;
} rec_mutex_t;

int rec_mutex_lock(rec_mutex_t *rec_m) {
  pthread_mutex_lock(&rec_m->lock);

  // checa se o lock está livre e se está na mesma thread
  if (rec_m->c == 0) { // Lock livre
    rec_m->c = 1;
    rec_m->thr = pthread_self();
  }
  else { // Lock travado, mesma thread */
    if (pthread_equal(rec_m->thr, pthread_self())) {
      rec_m->c++;
    }
    else { // Lock travado, outra thread: esta thread deve esperar (var. condição)
      while (rec_m->c != 0)
        pthread_cond_wait(&rec_m->cond,&rec_m->lock);
      rec_m->thr = pthread_self();
      rec_m->c = 1;
    }
  }
  
  pthread_mutex_unlock(&rec_m->lock);
  return 0;
}

int rec_mutex_unlock(rec_mutex_t *rec_m) {
  pthread_mutex_lock(&rec_m->lock);

  // identificação de erros
  if (rec_m->c == 0 || !pthread_equal(rec_m->thr, pthread_self())) {
    pthread_mutex_unlock(&rec_m->lock);
    return ERROR;
  }
  else {
    rec_m->c--;
    if (rec_m->c == 0)
      pthread_cond_signal(&rec_m->cond);
  }
  
  pthread_mutex_unlock(&rec_m->lock);
  return 0;
}
```

> [!note] obs:
> o lock é utilizado de fato para gerenciar as áreas críticas que querem usar o lock recursivo. o controle do uso do lock em uma mesma thread é na verdade controlado pelo contador e variável condição
>
> é esperado que uma mesma thread primeiro trave o lock (n vezes recursivamente) e depois o libere (n vezes, voltando a recursão); não deveria ser possível outra thread [2] tentar liberá-lo sendo que a thread [1] está em posse dele. por isso que essa tentativa deve emitir um erro

# Semáforos

controle baseado em uma variável "semáforo" que funciona como contador, com operações *down* e *up* (generalizando *sleep* e *wakeup*)

quando um processo deseja acessar o recurso compartilhado, deve executar a função **DOWN**:
- se semáforo > 0, semáforo é decrementado em 1 e o processo tem acesso exclusivo ao recurso
- se semáforo == 0, o processo fica em espera até que semáforo > 0

quando o processo termina de acessar o recurso, deve executar **UP**:
- incrementa semáforo em 1 e libera acesso ao recurso

em geral, semáforos geram as mesmas soluções que locks aliados a variáveis condição. mas não dispensam o uso de locks em vários casos de regiões críticas, mas facilitam o controle por variáveis

a solução não é única entre diferentes SOs, mas é idêntica em Windows e UNIX

biblioteca em C:
```c
#include <semaphore.h>

sem_t semaforo;

// inicialização: referência para o semáforo, flag (0 thread, 1 processo) e valor inicial
sem_init(&semaforo, proc_ou_thread, inicial);

// espera semáforo; quando é liberado, decresce em 1 e tem acesso (DOWN)
sem_wait(&semaforo);

// libera semáforo, acrescentando 1 (UP)
sem_post(&semaforo);

// escreve o valor atual do semáforo na variável passada
sem_getvalue(&semaforo, &contador);
```

<br>

## exemplo: produtores e consumidores

produtores e consumidores devem trabalhar com um buffer. há 2 contadores, um para próxima posição a ser escrita, outro para a próxima ser consumida. o buffer é cíclico, então quando um produtor escreve na última posição, retorna para a primeira

usamos 2 semáforos:
- um de posições ocupadas, que é incrementado quando um produtor escreve no buffer (eles dão UP), e decrementado quando um consumidor consome do buffer (dão DOWN)
- outro de posições livres, incrementado quando um consumidor consome (UP), decrementado quando um produtor escreve (DOWN)

nessa implementação, é garantido que o contador do consumidor sempre está "atrás" do contador do produtor. sempre que eles se igualam:
- ou todas as posições estão livres e o semáforo só permite produtores
- out todas as posições estão ocupadas e o semáforo só permite consumidores

assim, é tranquilo usar **locks separados para produtores e consumidores**, pois a **região crítica entre os dois tipos é resolvida pelo semáforo**. nunca um consumidor vai ler um dado sendo escrito por um produtor. apenas precisamos garantir que não teremos 2 produtores ou 2 consumidores executando ao mesmo tempo, pois eles compartilham um contador

## Problema - Jantar dos Filósofos

há 5 pratos em uma mesa redonda, intercalados por 5 talheres. há 5 filósofos que querem comer e, depois de comer parte do jantar, pensar

para comer, um filósofo precisa dos dois talheres adjacentes ao seu prato. enquanto um filósofo come, seus vizinhos não podem comer, pois falta talher

#### tentativa 1:
vetor de semáforos, com um semáforo de 1 permissão para cada talher. cada filósofo, pra comer, pega primeiro o talher à sua direita e depois à esquerda

problema: deadlock! todos os filósofos podem pegar apenas um talher e não sobra nenhum, de forma que todos têm apenas 1 talher e ficam esperando o seu vizinho à esquerda livrar o talher

#### tentativa 2:
as threads pegam um lock para pegar os dois semáforos

problema: ineficiente, oferece baixa concorrência. tem chance de um filósofo pegar seus talheres e um vizinho tentar também, mas ficar esperando um semáforo em posse do lock, travando todos os demais filósofos que até poderiam estar comendo

#### tentativa 3:
o último a tentar comer troca a ordem que tenta pegar os talheres

problema: também ineficiente. também é possível que tenham dois filósofos comendo ao mesmo tempo, mas tem chance de apenas um filósofo ter 2 talheres e os demais, 1, de forma que só um come por vez

### possíveis soluções

coordenador centralizado dos talheres/recursos: filósofo come apenas com 2 talheres adjacentes livres \
problema: o sistema depende da eficiência e disponibilidade do coordenador

escalonamento

#### solução

funções de pegar e devolver talher são controladas por locks. cada filósofo pode ter 3 estados: FAMINTO, PENSANDO e COMENDO. além disso, é introduzida uma função "teste" pra verificar se um filósofo pode comer:

teste:
- se o filósofo em teste estiver FAMINTO e seus vizinhos não estão comendo, libera o talher (logo ele vai tentar pegar o talher ou já tentou e outro filósofo fez o teste para ele)
- se o filósofo não estiver FAMINTO ou um dos vizinhos ainda estiver comendo, nada é feito

fluxo geral:
- se um filósofo não está mais PENSANDO, tenta pegar um talher para comer
- ao tentar pegar talher, o filósofo (sob um lock comum) troca seu estado para FAMINTO e faz o "teste" para saber se pode comer. daí, fora do lock, tenta pegar o semáforo do talher
- ao terminar de comer, um filósofo volta a pensar e passa os talheres para seus vizinhos pela função "teste" em seus índices (primeiro um lado, depois o outro)

assim, se um filósofo pega um talher, seus vizinhos FAMINTOS o esperam terminar de comer pra tentar pegar seus talheres. quando termina de comer, dá certa prioridade para seus vizinhos pegarem seus talheres em seguida

implementação: [filosofos.c](./exercises/filosofos.c)

<br>

problema: starvation. é possível que dois filósofos, separados por um terceiro filósofo no meio deles, combinem de só tentar pegar o talher quando o outro termina de comer. o do meio pode nunca comer ;(

uma tentativa de resolver isso seria os filósofos esperarem em uma fila, mas aí reduzimos a concorrência, pois é possível que alguém no fim da fila pudesse estar comendo logo em sequência, possivelmente sem atrasar ninguém

# Barreiras

garante que todas threads/processos chegaram a um ponto do programa, fazendo os que chegaram primeiro esperem os demais

é inicializada com um valor $n$. quando $n$ threads/processos chegam, a barreira é "vencida"

### Implementação

#### tentativa 1

semáforo com 0 permissões. as threads vão chegando e param num `sem_wait()` quando as $n$ threads chegam, a última dá `sem_post()` no semáforo e cada uma das seguintes dá um `sem_post()` após sua espera

problema: teremos $n$ waits e $n+1$ posts, vai sobrar uma permissão e a barreira fica sempre liberada nos próximos usos

#### tentativa 2

fazemos o mesmo esquema, mas a última a sair da barreira executa `sem_wait()`, pra fechar a barreira novamente \
temos $n+1$ posts, $n+1$ waits

considere que essa implementação usa contadores "globais" no programa para o controle do fluxo

por fim, podemos fazer os contadores serem únicos para cada barreira, permitindo a criação de várias barreiras. isso seria uma 3ª tentativa

porém, ambas as soluções são suscetíveis a um problema similar ao da primeira:\
se a barreira for utilizada mais de uma vez, é possível que uma thread chege nela enquanto ela está sendo esvaziada: as threads que venceram a barreira ainda estão a deixando, mas uma **nova thread aproveitou e também atravessou a barreira**

#### roleta dupla

precisamos garantir que
- $n$ threads são necessárias pra vencer uma barreira
- enquanto uma barreira estiver vencida, nenhuma nova thread deve atravessá-la
- após ser vencida e esvaziada, a barreira pode ser utilizada novamente

resolvemos uma com uma roleta dupla:
- uma de entrada na barreira (trava threads que chegaram com a barreira já vencida)
- outra de saída (trava as barreiras que devem vencê-la)

2 semáforos: um pra entrar na barreira, outro pra sair. $n$ é o número de threads necessárias pra vencer a barreira e $c$ é a contagem de threads na barreira
1. se for a $n$-ésima thread ($c = n$), primeiro espera permissão de saída, `sem_wait(saida)`, e libera 1 entrada `sem_post(entrada)` para a próxima thread
2. quando uma thread chega, espera permissão de entrada com `sem_wait(entrada)`
3. libera a permissão de entrada `sem_post(entrada)`
4. se for a última thread a sair ($c = 0$), espera entrada `sem_wait(entrada)` e libera saída `sem_post(saida)`
5. espera `sem_wait(saida)` e libera `sem_post(saida)` para a próxima

![barreira_roleta_dupla.png](media/barreira_roleta_dupla.png)

exercícios:
- print ABCD em ordem: [ABCD_barreira.c](exercises/ABCD_barreira.c)
- multiplicação de matrizes: [matriz_multiplicaco_barreira.c](exercises/matriz_multiplicaco_barreira.c)

> [!note]
> ainda é necessário tomar cuidado com quais threads acessam a barreira. simplificadamente, cada barreira deve ser acessada apenas pelo conjunto de threads que devem vencê-la. porém, é possível criar um conjunto de $M$ threads e uma barreira de $n = M/2$ threads necessárias, então metade das threads terão um momento de vencer essa barreira e a outra metade deverá vencê-la em outro momento
>
> chuto que é possível ter um cenário assim, em que todo o conjunto de threads pode se separar em subconjuntos disjuntos e deve poder alternar de papel ao longo da execução. mas provavelmente é melhor buscar outra implementação, juntamente com barreiras

