#include "prime.h"

#include <cerrno>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <new>

static bool
read_number (const char *str, ull *value)
{
  if (*str < '0' || *str > '9')
    return false;

  char *end;
  errno = 0;
  *value = strtoull (str, &end, 10);
  return errno == 0 && *end == '\0';
}

int
main (int argc, char *argv[])
{
  ull threads_count, n;
  if (argc != 3 || !read_number (argv[1], &threads_count)
      || threads_count == 0 || threads_count > UINT_MAX
      || !read_number (argv[2], &n))
    {
      fprintf (stderr, "Usage: %s p n\n", argv[0]);
      return 1;
    }

  unsigned int p = (unsigned int)threads_count;
  shared_data shared;
  thread_data *args = new (std::nothrow) thread_data[p];
  pthread_t *threads = p > 1 ? new (std::nothrow) pthread_t[p - 1] : nullptr;
  shared.blocks = new (std::nothrow) block_data[p];
  int ret = 0;

  if (!args || (p > 1 && !threads) || !shared.blocks)
    {
      fprintf (stderr, "Not enough memory\n");
      ret = 2;
    }
  else if (pthread_barrier_init (&shared.barrier, nullptr, p))
    {
      fprintf (stderr, "Cannot initialize barrier\n");
      ret = 3;
    }
  else
    {
      pthread_mutex_lock (&shared.start);
      unsigned int m = 0;
      for (; m < p; ++m)
        {
          args[m].n = n;
          args[m].m = m;
          args[m].p = p;
          args[m].shared = &shared;
          if (m && pthread_create (threads + m - 1, nullptr, thread_func,
                                   args + m))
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
        pthread_join (threads[i - 1], nullptr);

      if (!ret)
        {
          ull res = args[0].result;
          printf ("Result = %llu\n", res);
          double total = 0;
          for (unsigned int i = 0; i < p; ++i)
            {
              printf ("Thread %u CPU time = %.6f s\n", i, args[i].time);
              total += args[i].time;
            }
          printf ("Total CPU time = %.6f s\n", total);
        }
      pthread_barrier_destroy (&shared.barrier);
    }

  pthread_mutex_destroy (&shared.start);
  delete[] args;
  delete[] threads;
  delete[] shared.blocks;
  return ret;
}
