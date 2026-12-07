#include "thread.h"
#include "solve.h"

#include <sys/time.h>

void
reduce_result (int p, int *a, double *value, int m)
{
  static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
  static pthread_cond_t c_in = PTHREAD_COND_INITIALIZER;
  static pthread_cond_t c_out = PTHREAD_COND_INITIALIZER;
  static int t_in = 0;
  static int t_out = 0;
  static int *res = nullptr;
  static double best_value = 0;
  static int best_m = 0;

  if (p <= 1)
    return;

  pthread_mutex_lock (&mutex);

  if (res == nullptr)
    {
      res = a;
      if (value)
        {
          best_value = *value;
          best_m = m;
        }
    }
  else if (*a < 0)
    {
      if (*res >= 0 || *a > *res)
        *res = *a;
    }
  else if (*res >= 0)
    {
      if (!value)
        *res += *a;
      else if (*a > *res || (*a == *res && m < best_m))
        {
          *res = *a;
          best_value = *value;
          best_m = m;
        }
    }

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

  if (res != a)
    *a = *res;
  if (value)
    *value = best_value;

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
    {
      ap->res = ERROR_THREAD;
      return nullptr;
    }

  ap->res = t13_solve (ap->name, ap->m, ap->p);
  return nullptr;
}

double
get_full_time ()
{
  struct timeval buf;
  gettimeofday (&buf, nullptr);
  return buf.tv_sec + buf.tv_usec / 1.e6;
}
