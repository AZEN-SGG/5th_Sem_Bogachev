#include "solve_09.h"

int
t9_solve (double (*f) (double), double a, double b, double eps, int m,
          double *x)
{
  double c = a + (b - a) * 0.5;
  double y_a = f (a), y_c = f (c), y_b = f (b);

  for (int it = 1; it <= m; ++it)
    {
      if (b - a - eps < DBL_EPSILON || c - a < DBL_EPSILON
          || b - c < DBL_EPSILON)
        {
          *x = c;
          if (y_a > y_c && y_a >= y_b)
            *x = a;
          else if (y_b > y_c)
            *x = b;
          return it;
        }

      if (y_a > y_c && y_a >= y_b)
        {
          b = c;
          y_b = y_c;
          c = a + (b - a) * 0.5;
          y_c = f (c);
          continue;
        }
      if (y_b > y_c)
        {
          a = c;
          y_a = y_c;
          c = a + (b - a) * 0.5;
          y_c = f (c);
          continue;
        }

      double s0 = (y_c - y_a) / (c - a);
      double s1 = (y_b - y_c) / (b - c);
      double q = (s1 - s0) / (b - a);
      double u;
      if (c - a > b - c)
        u = a + (c - a) * 0.5;
      else
        u = c + (b - c) * 0.5;

      if (q < 0)
        {
          double vertex = a + (c - a) * 0.5 - s0 / (2 * q);
          if (a < vertex && vertex < b
              && fabs (vertex - c) - eps >= DBL_EPSILON)
            u = vertex;
        }

      if (fabs (u - c) < DBL_EPSILON)
        {
          *x = c;
          return it;
        }

      double y = f (u);
      if (u < c)
        {
          if (y > y_c)
            {
              b = c;
              y_b = y_c;
              c = u;
              y_c = y;
            }
          else
            {
              a = u;
              y_a = y;
            }
        }
      else
        {
          if (y > y_c)
            {
              a = c;
              y_a = y_c;
              c = u;
              y_c = y;
            }
          else
            {
              b = u;
              y_b = y;
            }
        }
    }

  return -1;
}
