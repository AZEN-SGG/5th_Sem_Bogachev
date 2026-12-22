#include "io_status.h"
#include "thread.h"

#include <cstdio>
#include <new>

static int
read_array (const char *name, double *a, size_t n)
{
  FILE *fp = fopen (name, "r");
  int res = SUCCESS;
  if (!fp)
    return ERROR_OPEN;
  for (size_t i = 0; i < n; ++i)
    if (fscanf (fp, "%lf", a + i) != 1)
      {
        res = ERROR_READ;
        break;
      }
  if (fclose (fp))
    res = ERROR_READ;
  return res;
}

int
main (int argc, char *argv[])
{
  int p, n1, n2, u;
  if (!(argc == 5 && sscanf (argv[1], "%d", &p) == 1 && p > 0
        && sscanf (argv[2], "%d", &n1) == 1 && n1 > 0
        && sscanf (argv[3], "%d", &n2) == 1 && n2 > 0))
    {
      fprintf (stderr, "Usage: %s p n1 n2 filename\n", argv[0]);
      return ERROR_ARGS;
    }

  size_t n = (size_t)n1 * n2;
  double *a = new (std::nothrow) double[n];
  if (!a)
    {
      fprintf (stderr, "Not enough memory\n");
      return ERROR_MEM;
    }
  int status = read_array (argv[4], a, n);
  if (status != SUCCESS)
    {
      fprintf (stderr, "%s: %s\n", argv[4],
               status == ERROR_OPEN ? "Cannot open file" : "Cannot read matrix");
      delete[] a;
      return status;
    }

  Args *ap = new (std::nothrow) Args[p];
  pthread_t *tid = new (std::nothrow) pthread_t[p];
  if (!ap || !tid)
    {
      fprintf (stderr, "Not enough memory\n");
      delete[] tid;
      delete[] ap;
      delete[] a;
      return ERROR_MEM;
    }

  thread_start start;
  for (u = 0; u < p; ++u)
    {
      ap[u].a = a;
      ap[u].n1 = n1;
      ap[u].n2 = n2;
      ap[u].m = u + 1;
      ap[u].p = p;
      ap[u].start = &start;
    }
  for (u = 1; u < p; ++u)
    if (pthread_create (tid + u, nullptr, thread_func, ap + u))
      break;

  pthread_mutex_lock (&start.mutex);
  start.status = u == p ? 1 : -1;
  pthread_cond_broadcast (&start.cond);
  pthread_mutex_unlock (&start.mutex);

  if (u == p)
    thread_func (ap);
  else
    status = ERROR_THREAD;
  for (int v = 1; v < u; ++v)
    pthread_join (tid[v], nullptr);

  if (status == SUCCESS && (ap[0].res < 0))
    ap[0].res = -ap[0].res;


  if (status == SUCCESS)
    {
      double total = 0;
      for (int i = 0; i < n1; ++i)
        {
          const double *row = a + (size_t)i * n2;
          printf ("%lf", row[0]);
          for (int j = 1; j < n2; ++j)
            printf (" %lf", row[j]);
          printf ("\n");
        }
      printf ("Changed: %d\n", ap[0].res);
      for (int v = 0; v < p; ++v)
        {
          printf ("Thread %d CPU: %.6f\n", ap[v].m, ap[v].t);
          total += ap[v].t;
        }
      printf ("Total CPU: %.6f\n", total);
    }
  else if (status == ERROR_MEM)
    fprintf (stderr, "Not enough memory\n");
  else
    fprintf (stderr, "Cannot create thread\n");

  pthread_cond_destroy (&start.cond);
  pthread_mutex_destroy (&start.mutex);
  delete[] tid;
  delete[] ap;
  delete[] a;
  return status;
}
