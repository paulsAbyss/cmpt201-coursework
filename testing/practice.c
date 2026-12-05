#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUMBER 5
static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
static int counter = 0;

static void *myThread(void *arg) {

  pthread_mutex_lock(&mtx);
  for (int i = 0; i < 100000; i++) {
    counter++;
  }

  pthread_mutex_unlock(&mtx);
  return 0;
}

int main() {

  pthread_t t1;
  pthread_create(&t1, NULL, &myThread, NULL);

  pthread_t t2;
  pthread_create(&t2, NULL, &myThread, NULL);

  pthread_join(t1, NULL);
  pthread_join(t2, NULL);
  printf("Count: %d\n", counter);
}
