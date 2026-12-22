#include "solve.h"
#include "thread.h"

#include <cfloat>
#include <cmath>

static bool
is_mean (double left, double curr, double right)
{
  if (curr < 0)
    return false;

  long double x = (long double)curr * curr;
  long double y = (long double)left * right;
  return std::abs (x - y) <= 4 * DBL_EPSILON * x;
}

int
t10_solve (double *a, int n, int m, int p)
{
  int count = n > 2 ? n - 2 : 0;
  int len = count / p, rest = count % p;
  int first = 1 + (m - 1) * len + (m - 1 < rest ? m - 1 : rest);
  int last = first + len + (m <= rest ? 1 : 0);
  double left = 0, boundary = 0;
  int res = 0;

  if (first < last)
    {
      left = a[first - 1];
      boundary = a[last];
    }
  reduce_sum (p);

  for (int k = first; k < last; ++k)
    {
      double curr = a[k];
      double right = k + 1 < last ? a[k + 1] : boundary;
      if (is_mean (left, curr, right))
        {
          double value = ((long double)left + curr + right) / 3;
          if (curr < value || curr > value)
            {
              a[k] = value;
              ++res;
            }
        }
      left = curr;
    }

  reduce_sum (p, &res);
  return res;
}
