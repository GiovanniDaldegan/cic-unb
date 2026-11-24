#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAXSIZE 10000 /* maximum matrix size */

pthread_barrier_t barrier;
int size;

int matrix1[MAXSIZE][MAXSIZE];
int matrix2[MAXSIZE][MAXSIZE];
int matrixR[MAXSIZE][MAXSIZE];

void *Worker(void *);

void print_matrix(int matrix[MAXSIZE][MAXSIZE], int num)
{
  printf("Matriz %d\n", num);

  for (int i = 0; i < size; i++)
  {
    for (int j = 0; j < size; j++)
    {
      printf("%d", matrix[i][j]);
      if (j < size - 1)
        printf(", ");
    }
    printf("\n");
  }
}

int main(int argc, char *argv[])
{
  int i, j;

  if (argc != 2 || atoi(argv[1]) == 0)
  {
    printf("O programa precisa de 1 argumento inteiro positivo.\n");
    return 0;
  }

  size = atoi(argv[1]);

  if (size > MAXSIZE)
  {
    printf("Tamanho muito grande!\n");
    return 0;
  }

  pthread_t workerid[size];

  for (i = 0; i < size; i++)
    for (j = 0; j < size; j++)
      matrix1[i][j] = 1;

  for (i = 0; i < size; i++)
    for (j = 0; j < size; j++)
      matrix2[i][j] = 2;

  for (i = 0; i < size; i++)
    for (j = 0; j < size; j++)
      matrixR[i][j] = 0;

  print_matrix(matrix1, 1);
  printf("\n");
  print_matrix(matrix2, 2);
  printf("\n");

  int *id;
  for (i = 0; i < size; i++)
  {
    id = (int *)malloc(sizeof(int));
    *id = i;
    pthread_create(&workerid[i], NULL, Worker, (void *)(id));
  }

  for (i = 0; i < size; i++)
  {
    if (pthread_join(workerid[i], NULL))
    {
      printf("\nERROR joining thread");
      exit(1);
    }
  }

  printf("\n");
  print_matrix(matrixR, 3);
  printf("\n");

  printf("Bye!\n");
}

void *Worker(void *arg)
{
  int myid = *(int *)(arg);
  int self = pthread_self();

  printf("worker %d (pthread id %d) has started\n", myid, self);

  if (myid > MAXSIZE)
  {
    printf("ID maior que o tamanho máximo!\n");
    exit(1);
  }

  int sum;
  for (int i = 0; i < size; i++)
  {
    sum = 0;
    for (int j = 0; j < size; j++)
      sum += matrix1[myid][j] * matrix2[j][myid];

    matrixR[myid][i] = sum;
  }
}
