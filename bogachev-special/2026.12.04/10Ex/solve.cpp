#include "solve.h"
#include "thread.h"

#include <cfloat>
#include <cmath>
#include <new>

struct part
{
  int first, last;
  long double sum;
};

static bool
is_mean (double left, double curr, double right)
{
  if (curr < 0)
    return false;

  long double x = (long double)curr * curr;
  long double y = (long double)left * right;
  return std::abs (x - y) <= 4 * DBL_EPSILON * x;
}

static void
add (long double x, long double &sum, long double &err)
{
  x -= err;
  long double next = sum + x;
  err = (next - sum) - x;
  sum = next;
}

static int
replace (double *a, int first, int last, double value)
{
  int res = 0;
  for (int i = first; i < last; ++i)
    if (a[i] < value || a[i] > value)
      {
        a[i] = value;
        ++res;
      }
  return res;
}

static void
join_parts (part *b, int n)
{
  for (int i = 0, j; i < n; i = j)
    {
      long double sum = b[i].sum, err = 0;
      for (j = i + 1; j < n && b[j - 1].last == b[j].first; ++j)
        add (b[j].sum, sum, err);

      int len = b[j - 1].last - b[i].first;
      if (len > 0)
        {
          double value = sum / len;
          for (int k = i; k < j; ++k)
            b[k].sum = value;
        }
    }
}

int
t10_solve (double *a, int n, int m, int p)
{
  if (n < 4)
    return 0;

  static part *b = nullptr;
  int count = n - 2;
  int len = count / p, rest = count % p;
  int first = 1 + (m - 1) * len + (m - 1 < rest ? m - 1 : rest);
  int last = first + len + (m <= rest ? 1 : 0);
  double left = a[first - 1], boundary = a[last];
  int start = first, res = 0;
  long double sum = 0, err = 0;

  if (m == 1)
    b = new (std::nothrow) part[2 * p];
  reduce_sum (p);
  if (!b)
    return -1;

  part *l = b + 2 * (m - 1), *r = l + 1;
  *l = {first, first, 0};
  for (int k = first; k < last; ++k)
    {
      double curr = a[k];
      double right = k + 1 < last ? a[k + 1] : boundary;
      if (is_mean (left, curr, right))
        add (curr, sum, err);
      else
        {
          if (start == first)
            *l = {start, k, sum};
          else if (k - start > 1)
            res += replace (a, start, k, sum / (k - start));
          start = k + 1;
          sum = err = 0;
        }
      left = curr;
    }
  *r = {start, last, sum};

  reduce_sum (p);
  if (m == 1)
    join_parts (b, 2 * p);
  reduce_sum (p);

  res += replace (a, l->first, l->last, l->sum);
  res += replace (a, r->first, r->last, r->sum);
  reduce_sum (p, &res);
  if (m == 1)
    delete[] b;
  return res;
}
