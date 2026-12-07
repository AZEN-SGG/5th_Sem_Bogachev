#ifndef THREAD_H
#define THREAD_H

#include <pthread.h>

struct thread_start
{
  pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
  pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
  int status = 0;
};

class Args
{
public:
  const char *name = nullptr;
  int m = 0;
  int p = 0;
  int res = 0;
  thread_start *start = nullptr;

  Args () = default;
  Args (const Args &) = delete;
  Args (Args &&) = default;
  Args & operator= (const Args &) = delete;
  Args & operator= (Args &&) = default;
  ~Args () = default;
};

void reduce_result (int p, int *a, double *value = nullptr, int m = 0);
void * thread_func (void *ptr);
double get_full_time ();

#endif
