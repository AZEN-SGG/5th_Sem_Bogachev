#include "rotation.h"
#include "product.h"

static void
rotate_small (double *p, double *q, const double c, const double s)
{
  double u = *p, v = *q;
  *p = product (c, u) - product (s, v);
  *q = product (s, u) + product (c, v);
}

static inline void
rotate (double *p, double *q, const double c, const double s)
{
  double u = *p, v = *q;
  if (std::min (std::abs (c), std::abs (s)) >= SQRT_DBL_MIN
      && std::min (std::abs (u), std::abs (v)) >= SQRT_DBL_MIN)
    {
      *p = c * u - s * v;
      *q = s * u + c * v;
      return;
    }
  rotate_small (p, q, c, s);
}

void
rotation_method (const size_t n, double *a, double *x, double *b)
{
  for (size_t k = 0, kn = 0; k + 2 < n; ++k, kn += n)
    {
      const size_t p = k + 1;
      double *row = a + kn, *u = row + n;

      for (size_t q = n - 1; q > p; --q)
        {
          if (std::abs (row[q]) <= 0)
            continue;

          double *v = a + q * n;
          double r = std::hypot (row[p], row[q]);
          double c = quotient (row[p], r), s = quotient (-row[q], r);
          row[p] = r;
          row[q] = 0;

          size_t j = p + 1;
          for (size_t jn = j * n; j < q; ++j, jn += n)
            rotate (u + j, a + jn + q, c, s);

          for (++j; j + 3 < n; j += 4)
            {
              rotate (u + j, v + j, c, s);
              rotate (u + j + 1, v + j + 1, c, s);
              rotate (u + j + 2, v + j + 2, c, s);
              rotate (u + j + 3, v + j + 3, c, s);
            }
          for (; j < n; ++j)
            rotate (u + j, v + j, c, s);

          double el = u[q];
          rotate (u + p, &el, c, s);
          rotate (u + q, v + q, c, s);
          rotate (u + p, u + q, c, s);
          v[q] = product (s, el) + product (c, v[q]);
        }
    }

  for (size_t i = 0, in = 0; i + 1 < n; ++i, in += n)
    {
      x[i] = a[in + i];
      b[i] = a[in + i + 1];
    }

  x[n - 1] = a[n * n - 1];
}
