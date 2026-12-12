#include <cerrno>
#include <cstdio>
#include <new>

#include "prime.h"

int
main (int argc, char *argv[])
{
  ull n, res;
  unsigned int p, m;
  double total = 0;
  thread_data *args;
  pthread_t *threads;
  shared_data shared;
  int ret = 0;

  errno = 0;
  if (!(argc == 3 && argv[1][0] >= '0' && argv[1][0] <= '9'
        && sscanf (argv[1], "%u", &p) == 1 && p > 0
        && argv[2][0] != '-'
        && sscanf (argv[2], "%llu", &n) == 1 && errno == 0))
    {
      fprintf (stderr, "Usage: %s p n\n", argv[0]);
      return 1;
    }

  args = new (std::nothrow) thread_data[p];
  if (!args)
    {
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  threads = new (std::nothrow) pthread_t[p];
  if (!threads)
    {
      delete[] args;
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  shared.blocks = new (std::nothrow) block_data[p];
  if (!shared.blocks)
    {
      delete[] args;
      delete[] threads;
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  if (pthread_barrier_init (&shared.barrier, nullptr, p))
    {
      fprintf (stderr, "Cannot initialize barrier\n");
      ret = 3;
    }
  else
    {
      pthread_mutex_lock (&shared.start);
      for (m = 0; m < p; ++m)
        {
          args[m].n = n;
          args[m].m = m;
          args[m].p = p;
          args[m].shared = &shared;
          if (m && pthread_create (threads + m, nullptr, thread_func, args + m))
            break;
        }
      shared.ready = m == p;
      pthread_mutex_unlock (&shared.start);

      if (shared.ready)
        thread_func (args);
      else
        {
          fprintf (stderr, "Cannot create thread\n");
          ret = 3;
        }

      for (unsigned int i = 1; i < m; ++i)
        pthread_join (threads[i], nullptr);
      pthread_barrier_destroy (&shared.barrier);
    }
  pthread_mutex_destroy (&shared.start);

  if (!ret)
    {
      res = args[0].result;
      printf ("Result = %llu\n", res);
      for (m = 0; m < p; ++m)
        {
          fprintf (stdout, "Thread %u CPU time = %.6f s\n", m, args[m].time);
          total += args[m].time;
        }
      fprintf (stdout, "Total CPU time = %.6f s\n", total);
    }

  delete[] args;
  delete[] threads;
  delete[] shared.blocks;
  return ret;
}
