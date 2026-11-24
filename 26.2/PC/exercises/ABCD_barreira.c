#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define PAC 10
#define PBD 5

pthread_barrier_t barrier;
pthread_barrier_t barrier_lf;

void *func_pac(void *arg)
{
  int myid = *(int *)(arg);
  int n = 2;
  while (n-- > 0)
  {
    // pthread_barrier_wait(&barrier); // espera lf
    printf("A");
    pthread_barrier_wait(&barrier); // espera pra B

    pthread_barrier_wait(&barrier); // espera pra C
    printf("C");
    pthread_barrier_wait(&barrier); // espera pra D
    pthread_barrier_wait(&barrier); // espera LF geral
  }
}

void *func_pbd(void *arg)
{
  int myid = *(int *)(arg);
  int n = 2;
  while (n-- > 0)
  {
    pthread_barrier_wait(&barrier); // espera pra B
    printf("B");

    pthread_barrier_wait(&barrier); // espera pra C

    pthread_barrier_wait(&barrier); // espera pra D
    printf("D");

    pthread_barrier_wait(&barrier_lf); // espera LF
    if (myid == 0)
    {
      if (n == 0)
      {
        sleep(2); // brincando com o fato de que o buffer de stdout espera flush ou line feed
        fflush(stdout);
      }
      else
        printf("\n");
    }
    pthread_barrier_wait(&barrier); // espera LF geral
  }
}

int main(int argc, char *argv[])
{

  pthread_t pacId[PAC];
  pthread_t pbdId[PBD];

  pthread_barrier_init(&barrier, NULL, PAC + PBD);
  pthread_barrier_init(&barrier_lf, NULL, PBD);

  int *id;
  int i;
  for (i = 0; i < PAC; i++)
  {
    id = (int *)malloc(sizeof(int));
    *id = i;
    pthread_create(&pacId[i], NULL, func_pac, (void *)(id));
  }
  for (i = 0; i < PBD; i++)
  {
    id = (int *)malloc(sizeof(int));
    *id = i;
    pthread_create(&pbdId[i], NULL, func_pbd, (void *)(id));
  }

  for (i = 0; i < PAC; i++)
  {
    if (pthread_join(pacId[i], NULL))
    {
      printf("\n ERROR joining thread");
      exit(1);
    }
  }

  for (i = 0; i < PBD; i++)
  {
    if (pthread_join(pbdId[i], NULL))
    {
      printf("\n ERROR joining thread");
      exit(1);
    }
  }

  printf("\nBye!\n");
}
