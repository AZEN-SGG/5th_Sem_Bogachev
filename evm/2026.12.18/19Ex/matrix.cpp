#include "matrix.h"
#include "product.h"

double
get_matrix_norm (const size_t n, const double *a, double *trace, double *sum)
{
  double norm = 0, tr = 0, sq = 0;

  for (size_t i = 0, in = 0; i < n; ++i, in += n)
    {
      double row = 0, el = 0;
      tr += a[in + i];

      for (size_t j = 0; j < n; ++j)
        {
          double v = a[in + j];
          row += std::abs (v);
          el += square (v);
        }

      sq += el;
      if (row > norm)
        norm = row;
    }

  *trace = tr;
  *sum = std::sqrt (sq);
  return norm;
}

void
get_residuals (const size_t n, const double *x, const double norm,
               const double trace, const double sum, double *r1, double *r2)
{
  double tr = 0, sq = 0;

  for (size_t i = 0; i < n; ++i)
    {
      tr += x[i];
      sq += square (x[i]);
    }

  *r1 = norm > 0 ? quotient (std::abs (trace - tr), norm) : 0;
  *r2 = norm > 0 ? quotient (std::abs (sum - std::sqrt (sq)), norm) : 0;
}
