#include "array_io.h"
#include "io_status.h"
#include <cmath>
#include <cstdio>

io_status
read_matrix (const size_t n, double *a, const char *filename)
{
  size_t index = 0;
  double temp;
  FILE *fp = fopen (filename, "r");

  if (!fp)
    return ERROR_OPEN;

  for (size_t i = 0; i < n; i++)
    for (size_t j = 0; j < n; j++)
      {
        if (fscanf (fp, "%lf", &temp) == 1)
          {
            a[index++] = temp;
            if (j < i && std::abs (temp - a[j * n + i]) > 0)
              {
                fclose (fp);
                return ERROR_SYMMETRY;
              }
          }
        else
          {
            fclose (fp);
            return ERROR_READ;
          }
      }

  fclose (fp);
  return SUCCESS;
}

void
print_matrix (size_t n, const double *a, size_t r)
{
  FILE *fp = stdout;
  size_t np = (n > r ? r : n);

  for (size_t i = 0; i < np; i++)
    {
      for (size_t j = 0; j < np; j++)
        fprintf (fp, " %10.3e", a[i * n + j]);
      fprintf (fp, "\n");
    }
}

void
init_matrix (const size_t n, double *a, const int s)
{
  double (*q) (int, int, int);
  double (*f[]) (int, int, int) = { f1, f2, f3, f4 };
  size_t i, j;
  q = f[s - 1];
  for (i = 0; i < n; i++)
    for (j = 0; j < n; j++)
      a[i * n + j] = q (n, i + 1, j + 1);
}

int
read_or_init_matrix (const size_t n, double *a, const char *filename,
                     const int s)
{
  if (filename)
    {
      io_status ret;
      ret = read_matrix (n, a, filename);
      do
        {
          switch (ret)
            {
            case SUCCESS:
              continue;
            case ERROR_OPEN:
              fprintf (stderr, "Cannot open %s\n", filename);
              break;
            case ERROR_READ:
              fprintf (stderr, "Cannot read %s\n", filename);
              break;
            case ERROR_SYMMETRY:
              fprintf (stderr, "The matrix in %s is not symmetric\n",
                       filename);
              break;
            }
          return 3;
        }
      while (0);
    }
  else
    init_matrix (n, a, s);

  return 0;
}

void
print_vector (const size_t n, const double *vec, const size_t r)
{
  FILE *fp = stdout;
  const size_t np = (n > r ? r : n);

  for (size_t i = 0; i < np; i++)
    fprintf (fp, " %10.3e", vec[i]);

  fprintf (fp, "\n");
}

void
print_diagonal (const size_t n, const double *x, const size_t m)
{
  const size_t np = (n > m ? m : n);

  for (size_t i = 0; i < np; ++i)
    {
      for (size_t j = 0; j < np; ++j)
        fprintf (stdout, " %10.3e", i == j ? x[i] : 0.);
      fprintf (stdout, "\n");
    }
}
