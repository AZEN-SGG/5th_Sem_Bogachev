#include <cstdio>
#include <cstdlib>
#include <new>
#include <sys/sysinfo.h>

#include "array_io.h"
#include "matrix.h"
#include "solve.h"

int
main (int argc, char *argv[])
{
  double t1 = 0, t2 = 0, *a, *b, *x, *work, r1 = -1, r2 = -1;
  int s, *d, task = 5;
  size_t n, m, p, r, c;
  thread_data *args;
  thread_shared shared;
  pthread_t *threads;
  char *filename = 0;
  comp_status ret;

  if (!((argc == 6 || argc == 7) && sscanf (argv[1], "%zu", &n) == 1
        && n > 0 && sscanf (argv[2], "%zu", &m) == 1 && m > 0
        && sscanf (argv[3], "%zu", &p) == 1 && p > 0
        && sscanf (argv[4], "%zu", &r) == 1
        && sscanf (argv[5], "%d", &s) == 1 && (s >= 0 && s <= 4)
        && (!(s == 0 && argc == 6))))
    {
      fprintf (stderr, "Usage: %s n m p r s [filename]\n", argv[0]);
      return 1;
    }

  if (argc == 7 && s == 0)
    filename = argv[6];
  c = get_nprocs () / 2;

  a = new (std::nothrow) double[n * n];
  if (!a)
    {
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  b = new (std::nothrow) double[n];
  if (!b)
    {
      delete[] a;
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  x = new (std::nothrow) double[n];
  if (!x)
    {
      delete[] a;
      delete[] b;
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  d = new (std::nothrow) int[n];
  if (!d)
    {
      delete[] a;
      delete[] b;
      delete[] x;
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  work = new (std::nothrow) double[(1 + 3 * p) * m * m];
  if (!work)
    {
      delete[] a;
      delete[] b;
      delete[] x;
      delete[] d;
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  args = new (std::nothrow) thread_data[p];
  if (!args)
    {
      delete[] a;
      delete[] b;
      delete[] x;
      delete[] d;
      delete[] work;
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  threads = new (std::nothrow) pthread_t[p];
  if (!threads)
    {
      delete[] a;
      delete[] b;
      delete[] x;
      delete[] d;
      delete[] work;
      delete[] args;
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  shared.r = r;
  shared.s = s;
  shared.filename = filename;
  shared.x = x;
  ret = t5_solve (n, m, p, c, a, b, d, work, &shared, args, threads);
  t1 = shared.t1;

  do
    {
      switch (ret)
        {
        case comp_status::SUCCESS:
          continue;
        case comp_status::ERROR_DBZ:
          fprintf (stderr, "Cholesky: zero or too small diagonal element\n");
          break;
        case comp_status::ERROR_SINGULAR:
          fprintf (stderr, "The matrix is degenerate\n");
          break;
        case comp_status::ERROR_THREAD:
          fprintf (stderr, "Cannot initialize or create pthreads\n");
          break;
        case comp_status::ERROR_CPU:
          fprintf (stderr, "Cannot bind a thread to its CPU\n");
          break;
        case comp_status::ERROR_INPUT:
          break;
        }

      delete[] a;
      delete[] b;
      delete[] x;
      delete[] d;
      delete[] work;
      delete[] args;
      delete[] threads;

      fprintf (stdout,
               "%s : Task = %d Res1 = %e Res2 = %e T1 = %.2f T2 = %.2f S = %d "
               "N = %zu M = %zu P = %zu\n",
               argv[0], task, r1, r2, t1, t2, s, n, m, p);

      return ret == comp_status::ERROR_INPUT ? 3 : 4;
    }
  while (0);

  init_vec_b (n, a, b);

  t2 = get_time ();
  r1 = get_r1 (n, m, a, b, x, work);

  r2 = get_r2 (n, x);
  t2 = get_time () - t2;

  fprintf (stdout, "Solution:\n");
  print_vector (n, x, r);

  fprintf (stdout, "\n");
  fprintf (stdout,
           "%s : Task = %d Res1 = %e Res2 = %e T1 = %.2f T2 = %.2f S = %d N = "
           "%zu M = %zu P = %zu\n",
           argv[0], task, r1, r2, t1, t2, s, n, m, p);

  delete[] a;
  delete[] b;
  delete[] x;
  delete[] d;
  delete[] work;
  delete[] args;
  delete[] threads;

  return 0;
}
