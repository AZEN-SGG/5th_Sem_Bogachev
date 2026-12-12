#ifndef PRIME_H
#define PRIME_H

#include <pthread.h>

using ull = unsigned long long int;

struct block_data
{
  ull count = 0, sum = 0;
};

struct shared_data
{
  pthread_mutex_t start = PTHREAD_MUTEX_INITIALIZER;
  pthread_barrier_t barrier;
  bool ready = false;
  block_data *blocks = nullptr;
  ull count = 0, sum = 0;
};

struct thread_data
{
  ull n = 0, result = 0;
  unsigned int m = 0, p = 0;
  shared_data *shared = nullptr;
  double time = 0;
};

ull prime_sum (ull n, unsigned int m, unsigned int p, shared_data *shared);
void * thread_func (void *ptr);

#endif
