#include "solve.h"
#include "thread.h"

#include <cstdio>
#include <new>

int
main (int argc, char *argv[])
{
  int task = 13;
  int p = argc - 1, u;
  Args *ap = nullptr;
  pthread_t *tid = nullptr;
  int res = ERROR_THREAD;
  double t;

  if (argc < 2)
    {
      fprintf (stderr, "Usage: %s filename [filename ...]\n", argv[0]);
      return 1;
    }

  ap = new (std::nothrow) Args[p];
  tid = new (std::nothrow) pthread_t[p];
  if (ap == nullptr || tid == nullptr)
    {
      delete[] ap;
      delete[] tid;
      fprintf (stderr, "Not enough memory: %d\n", ERROR_MEM);
      return 1;
    }

  thread_start start;
  for (u = 0; u < p; ++u)
    {
      ap[u].name = argv[u + 1];
      ap[u].m = u + 1;
      ap[u].p = p;
      ap[u].start = &start;
    }

  t = get_full_time ();
  for (u = 1; u < p; ++u)
    {
      if (pthread_create (tid + u, nullptr, thread_func, ap + u))
        break;
    }

  pthread_mutex_lock (&start.mutex);
  start.status = (u == p ? 1 : -1);
  pthread_cond_broadcast (&start.cond);
  pthread_mutex_unlock (&start.mutex);

  if (u == p)
    {
      thread_func (ap);
      res = ap[0].res;
    }

  for (int v = 1; v < u; ++v)
    pthread_join (tid[v], nullptr);
  t = get_full_time () - t;

  pthread_cond_destroy (&start.cond);
  pthread_mutex_destroy (&start.mutex);

  printf ("%s : Task = %d Result = %d Elapsed = %.2f\n",
          argv[0], task, res, t);

  delete[] ap;
  delete[] tid;
  return res < 0 ? 1 : 0;
}
