#define _GNU_SOURCE
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void *pthread_function(void *arg) {
  char *n = arg;
  printf("In thread %d: %s\n", gettid(), n);
  sleep(1);
  printf("thread done\n");
  return (void *)strlen(n);
}

int main() {
  pthread_t id1;

  for (int i = 0; i < 2; i++) {

    void (*threadi)(void *);

    threadi = pthread_function;

    if (pthread_create(&id1, NULL, pthread_function, "hello world") != 0) {

      perror("Unable to create a thread!");
      exit(EXIT_FAILURE);
    }
  }

  printf("done\n");
}
