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
  if (pthread_create(&id1, NULL, pthread_function, "hello world") != 0) {
    perror("Unable to create a thread!");
    exit(EXIT_FAILURE);
  }

  void *thread_ret = 0;

  if (pthread_join(id1, &thread_ret) != 0) {
    perror("Unable to create a thread!");
    exit(EXIT_FAILURE);
  }

  uint64_t retVal = (uint64_t)thread_ret;
  printf("Thread returned: %lu\n", (uint64_t)retVal);

  printf("done\n");
}
