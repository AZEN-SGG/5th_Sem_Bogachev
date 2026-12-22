#include "solve.h"

comp_status
t19_solve (const size_t n, double *a, double *x, double *work,
           const double eps, const double norm, size_t *iterations,
           double *t1, double *t2)
{
  double *b = work, *d = b + n, *e = d + n;
  comp_status ret;

  *t1 = clock ();
  rotation_method (n, a, x, b);
  *t1 = (clock () - *t1) / CLOCKS_PER_SEC;

  *t2 = clock ();
  ret = cholesky_method (n, x, b, d, e, eps, norm, iterations);
  *t2 = (clock () - *t2) / CLOCKS_PER_SEC;

  return ret;
}
