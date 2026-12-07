#include "solve.h"
#include "thread.h"

#include <math.h>

int
t11_solve (double *a, int n, int m, int p)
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
      if ((left < curr && curr > right) || (left > curr && curr < right))
        {
          double product = left * right;
          if (product >= 0)
            {
              double value = sqrt (product);
              a[k] = value;
              ++res;
            }
        }
      left = curr;
    }

  reduce_sum (p, &res);
  return res;
}
