#include "solve.h"

comp_status
t5_solve (const size_t n, const size_t m, const size_t p, const size_t c,
           double *a, double *b, int *d, double *work, thread_shared *shared,
           thread_data *args, pthread_t *threads)
{
  thread_barrier barrier;
  barrier.p = p;
  if (pthread_mutex_init (&barrier.mutex, nullptr))
    return comp_status::ERROR_THREAD;
  if (pthread_cond_init (&barrier.cond, nullptr))
    {
      pthread_mutex_destroy (&barrier.mutex);
      return comp_status::ERROR_THREAD;
    }

  const size_t size = m * m;
  for (size_t i = 0; i < p; ++i)
    {
      args[i].n = n;
      args[i].m = m;
      args[i].p = p;
      args[i].a = a;
      args[i].b = b;
      args[i].d = d;
      args[i].s = shared->s;
      args[i].norm = 0;
      args[i].shared = shared;
      args[i].barrier = &barrier;
      args[i].status = comp_status::SUCCESS;

      args[i].diagonal = work;
      args[i].block = work + (1 + 3 * i) * size;
      args[i].left = args[i].block + size;
      args[i].result = args[i].left + size;

      thread_init_cpu (args + i, c, i);
    }

  size_t i = 1;
  for (; i < p; ++i)
    if (pthread_create (threads + i, nullptr, thread_func, args + i))
      break;

  pthread_mutex_lock (&barrier.mutex);
  barrier.start = i == p ? 1 : -1;
  pthread_cond_broadcast (&barrier.cond);
  pthread_mutex_unlock (&barrier.mutex);

  comp_status status = comp_status::ERROR_THREAD;
  if (i == p)
    {
      thread_func (args);
      status = args[0].status;
    }

  for (size_t j = 1; j < i; ++j)
    pthread_join (threads[j], nullptr);

  pthread_cond_destroy (&barrier.cond);
  pthread_mutex_destroy (&barrier.mutex);
  return status;
}
