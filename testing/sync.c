#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUMBER 5
static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;

static void *myThread(void *arg) {
  int id = (int)(intptr_t)arg;

  printf("Philosopher %d: thinking\n", id);
  sleep(1);
  pthread_mutex_lock(&mtx);

  {
    printf("Philosopher %d: eating\n", id);
    sleep(2);

    printf("Philosopher %d: done eating\n", id);
  }
  pthread_mutex_unlock(&mtx);
  return NULL;
}

int main() {

  pthread_t t[NUMBER];
  for (int i = 0; i < NUMBER; i++) {
    pthread_create(&t[i], NULL, &myThread, (void *)(intptr_t)i);
  }
  for (int i = 0; i < NUMBER; i++) {
    pthread_join(t[i], NULL);
  }
}
