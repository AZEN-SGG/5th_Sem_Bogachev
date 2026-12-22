#include "io_status.h"
#include "thread.h"

#include <cstdio>
#include <new>

static int
read_array (const char *name, double *a, int n)
{
  FILE *fp = fopen (name, "r");
  int res = SUCCESS;
  if (!fp)
    return ERROR_OPEN;
  for (int i = 0; i < n; ++i)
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
  int p, n, u;
  if (!(argc == 4 && sscanf (argv[1], "%d", &p) == 1 && p > 0
        && sscanf (argv[2], "%d", &n) == 1 && n >= 0))
    {
      fprintf (stderr, "Usage: %s p n filename\n", argv[0]);
      return ERROR_ARGS;
    }

  double *a = new (std::nothrow) double[n];
  if (!a)
    {
      fprintf (stderr, "Not enough memory\n");
      return ERROR_MEM;
    }
  int status = read_array (argv[3], a, n);
  if (status != SUCCESS)
    {
      fprintf (stderr, "%s: %s\n", argv[3],
               status == ERROR_OPEN ? "Cannot open file" : "Cannot read array");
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
      ap[u].n = n;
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

  if (status == SUCCESS && ap[0].res < 0)
    status = ERROR_MEM;

  if (status == SUCCESS)
    {
      double total = 0;
      printf ("RESULT %d:", p);
      for (int i = 0; i < n; ++i)
        printf (" %lf", a[i]);
      printf ("\nChanged: %d\n", ap[0].res);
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
