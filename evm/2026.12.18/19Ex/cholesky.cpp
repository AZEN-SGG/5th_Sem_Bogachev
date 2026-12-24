#include "cholesky.h"
#include "product.h"

static size_t
cholesky_decomposition (const size_t m, const double *a, const double *b,
                        double *d, double *e, const double shift)
{
  double el = a[0] - shift;
  for (size_t i = 0; i + 1 < m; ++i)
    {
      if (el <= 0)
        return i;

      d[i] = std::sqrt (el);
      e[i] = quotient (b[i], d[i]);
      el = a[i + 1] - shift - square (e[i]);
    }

  if (el <= 0)
    return m - 1;

  d[m - 1] = std::sqrt (el);
  return m;
}

static comp_status
cholesky_block (size_t m, double *a, double *b, double *d, double *e,
                const double tol, const double precision, size_t *iterations,
                const size_t max_iterations)
{
  double low = 0;

  while (m > 2)
    {
      if (std::abs (b[m - 2]) <= tol)
        {
          --m;
          continue;
        }

      if (*iterations >= max_iterations)
        return comp_status::ERROR_ITERATIONS;

      double shift = a[m - 1];
      size_t k;
      while ((k = cholesky_decomposition (m, a, b, d, e, shift)) < m)
        {
          if (k == m - 1)
            {
              double el = square (e[k - 1]);
              double next = a[k] - el - precision;
              if (next < shift && (el <= std::abs (b[k - 1]) || next > low))
                {
                  shift = next;
                  continue;
                }
            }

          if (shift - low > precision)
            shift = product (shift + low, 0.5);
          else if (shift > 0)
            shift = 0;
          else
            shift -= std::fmax (std::abs (shift), precision);
        }
      low = shift;

      for (size_t i = 0; i + 1 < m; ++i)
        {
          a[i] = square (d[i]) + square (e[i]) + shift;
          b[i] = product (e[i], d[i + 1]);
        }
      a[m - 1] = square (d[m - 1]) + shift;
      ++(*iterations);
    }

  if (m == 2)
    {
      double mid = product (a[0] + a[1], 0.5);
      double r = std::hypot (product (a[0] - a[1], 0.5), b[0]);
      a[0] = mid + r;
      a[1] = mid - r;
    }

  return comp_status::SUCCESS;
}

comp_status
cholesky_method (const size_t n, double *a, double *b, double *d, double *e,
                 const double eps, const double norm, size_t *iterations)
{
  const double tol = product (eps, norm);
  const double precision = product (DBL_EPSILON, norm);
  size_t last = n;
  *iterations = 0;

  while (last)
    {
      size_t first = last - 1;
      while (first && std::abs (b[first - 1]) > tol)
        --first;

      comp_status ret = cholesky_block (last - first, a + first, b + first,
                                        d, e, tol, precision, iterations,
                                        1000 * n);
      if (ret != comp_status::SUCCESS)
        return ret;

      last = first;
    }

  return comp_status::SUCCESS;
}
