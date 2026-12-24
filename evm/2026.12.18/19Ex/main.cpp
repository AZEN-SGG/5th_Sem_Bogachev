#include <cstdio>
#include <cstdlib>
#include <new>

#include "array_io.h"
#include "matrix.h"
#include "product.h"
#include "solve.h"

int
main (int argc, char *argv[])
{
  double t1 = 0, t2 = 0, *a, *x, *work, r1 = -1, r2 = -1;
  double eps, norm, trace, sum;
  int s, res = 0;
  size_t n, m, iterations = 0;
  char *filename = 0;
  comp_status ret;

  if (!((argc == 5 || argc == 6) && sscanf (argv[1], "%zu", &n) == 1
        && n > 0 && sscanf (argv[2], "%zu", &m) == 1 && m > 0
        && sscanf (argv[3], "%lf", &eps) == 1 && eps > 0
        && sscanf (argv[4], "%d", &s) == 1 && (s >= 0 && s <= 4)
        && ((s == 0 && argc == 6) || (s != 0 && argc == 5))))
    {
      fprintf (stderr, "Usage: %s n m eps s [filename]\n", argv[0]);
      return 1;
    }

  if (s == 0)
    filename = argv[5];

  a = new (std::nothrow) double[n * n];
  if (!a)
    {
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  x = new (std::nothrow) double[n];
  if (!x)
    {
      delete[] a;
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  work = new (std::nothrow) double[3 * n];
  if (!work)
    {
      delete[] a;
      delete[] x;
      fprintf (stderr, "Not enough memory\n");
      return 2;
    }

  res = read_or_init_matrix (n, a, filename, s);
  if (res)
    {
      delete[] a;
      delete[] x;
      delete[] work;
      return res;
    }

  fprintf (stdout, "Matrix A:\n");
  print_matrix (n, a, m);

  norm = get_matrix_norm (n, a, &trace, &sum);
  double scale = 0;
  if (norm > 0 && norm < SQRT_DBL_MIN)
    {
      scale = norm;
      for (size_t i = 0; i < n * n; ++i)
        a[i] /= scale;
      norm = get_matrix_norm (n, a, &trace, &sum);
    }

  ret = t19_solve (n, a, x, work, eps, norm, &iterations, &t1, &t2);
  if (ret == comp_status::SUCCESS)
    {
      get_residuals (n, x, norm, trace, sum, &r1, &r2);
      if (scale > 0)
        for (size_t i = 0; i < n; ++i)
          x[i] = product (x[i], scale);

      fprintf (stdout, "Matrix A:\n");
      print_diagonal (n, x, m);

      fprintf (stdout, "Eigenvalues:\n");
      print_vector (n, x, m);
    }
  else
    {
      fprintf (stderr, "Cholesky: too many iterations\n");
      res = 4;
    }

  fprintf (stdout,
           "%s : Residual1 = %e Residual2 = %e Iterations = %zu "
           "Iterations1 = %zu Elapsed1 = %.2f Elapsed2 = %.2f\n",
           argv[0], r1, r2, iterations, iterations / n, t1, t2);

  delete[] a;
  delete[] x;
  delete[] work;

  return res;
}
