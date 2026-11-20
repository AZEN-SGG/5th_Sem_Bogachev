#ifndef THREAD_H
#define THREAD_H

#include <cstddef>
#include <pthread.h>

#include "comp_status.h"

struct thread_barrier
{
  pthread_mutex_t mutex;
  pthread_cond_t cond;
  size_t p = 0;
  size_t count = 0;
  size_t generation = 0;
  int start = 0;
  comp_status pending = comp_status::SUCCESS;
  comp_status status = comp_status::SUCCESS;
};

struct thread_shared
{
  size_t r = 0;
  int s = 0;
  const char *filename = nullptr;
  double *x = nullptr;
  double norm = 0, t1 = 0;
};

struct thread_data
{
  size_t n = 0, m = 0, p = 0, q = 0;
  int cpu = 0, s = 0;
  double norm = 0;
  double *a = nullptr, *b = nullptr;
  int *d = nullptr;
  double *diagonal = nullptr;
  double *block = nullptr, *left = nullptr, *result = nullptr;
  thread_barrier *barrier = nullptr;
  thread_shared *shared = nullptr;
  comp_status status = comp_status::SUCCESS;
};

double get_time ();

void thread_init_cpu (thread_data *args, const size_t c, const size_t i);

comp_status thread_sync (thread_data *args);

void * thread_func (void *ptr);

size_t thread_owner (const size_t row, const size_t p);

void thread_rows (const size_t first, const size_t p, const size_t q,
                  size_t *row, size_t *step);

#endif
