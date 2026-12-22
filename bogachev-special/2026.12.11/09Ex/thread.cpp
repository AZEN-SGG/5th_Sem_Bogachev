#include "thread.h"
#include "solve.h"

#include <time.h>

void
reduce_sum (int p, int *a)
{
  static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
  static pthread_cond_t c_in = PTHREAD_COND_INITIALIZER;
  static pthread_cond_t c_out = PTHREAD_COND_INITIALIZER;
  static int t_in = 0;
  static int t_out = 0;
  static int *res = nullptr;

  if (p <= 1)
    return;

  pthread_mutex_lock (&mutex);

  if (res == nullptr)
    res = a;
  else if (a != nullptr)
    *res += *a;

  ++t_in;
  if (t_in >= p)
    {
      t_out = 0;
      pthread_cond_broadcast (&c_in);
    }
  else
    {
      while (t_in < p)
        pthread_cond_wait (&c_in, &mutex);
    }

  if (res != a && a != nullptr)
    *a = *res;

  ++t_out;
  if (t_out >= p)
    {
      res = nullptr;
      t_in = 0;
      pthread_cond_broadcast (&c_out);
    }
  else
    {
      while (t_out < p)
        pthread_cond_wait (&c_out, &mutex);
    }

  pthread_mutex_unlock (&mutex);
}

void *
thread_func (void *ptr)
{
  Args *ap = (Args *)ptr;
  thread_start *start = ap->start;
  int status;

  pthread_mutex_lock (&start->mutex);
  while (start->status == 0)
    pthread_cond_wait (&start->cond, &start->mutex);
  status = start->status;
  pthread_mutex_unlock (&start->mutex);

  if (status < 0)
    return nullptr;

  struct timespec begin, end;
  clock_gettime (CLOCK_THREAD_CPUTIME_ID, &begin);
  ap->res = t9_solve (ap->a, ap->n1, ap->n2, ap->m, ap->p);
  clock_gettime (CLOCK_THREAD_CPUTIME_ID, &end);
  ap->t = end.tv_sec - begin.tv_sec + (end.tv_nsec - begin.tv_nsec) * 1.e-9;
  return nullptr;
}
