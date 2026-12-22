#include "io_status.h"
#include "solve.h"
#include "thread.h"

#include <cstddef>
#include <new>

static size_t
position (size_t k, int n2)
{
  size_t cols = n2 - 2;
  return (k / cols + 1) * n2 + k % cols + 1;
}

static int
extremum (const double *a, int n2)
{
  const double *up = a - n2, *down = a + n2;
  double x = *a;

  if (x >= up[-1] && x >= up[1] && x >= down[-1] && x >= down[1])
    return x < 1 || x > 1 ? 1 : 0;
  if (x <= up[-1] && x <= up[1] && x <= down[-1] && x <= down[1])
    return x < -1 || x > -1 ? -1 : 0;
  return 0;
}

int
t9_solve (double *a, int n1, int n2, int m, int p)
{
  if (n1 < 3 || n2 < 3)
    return 0;

  size_t count = (size_t)(n1 - 2) * (n2 - 2);
  size_t len = count / p, rest = count % p, q = m - 1;
  size_t first = q * len + (q < rest ? q : rest);
  if (q < rest)
    ++len;

  size_t step = n2 - 1;
  size_t size = len < 2 * step ? len : 2 * step;
  int *change = size ? new (std::nothrow) int[size] : nullptr;
  int res = size && !change ? 1 : 0;
  
  reduce_sum (p, &res);
  
  if (res)
    {
      delete[] change;
      return -ERROR_MEM;
    }

  size_t pos = 0, k = position (first, n2);
  size_t end = k - k % n2 + n2 - 1;
  for (size_t i = 0; i < len; ++i, ++k)
    {
      if (k == end)
        {
          k += 2;
          end += n2;
        }
      int value = extremum (a + k, n2);
      if (value)
        ++res;
      if (i >= 2 * step && change[pos])
        a[position (first + i - step, n2)] = change[pos];
      change[pos++] = value;
      if (pos == 2 * step)
        pos = step;
    }

  reduce_sum (p, &res);

  size_t head = len < step ? len : step;
  for (size_t i = 0; i < head; ++i)
    if (change[i])
      a[position (first + i, n2)] = change[i];

  size_t begin = len - (size - head);
  if (len < 2 * step)
    pos = step;
  for (size_t i = begin; i < len; ++i)
    {
      if (change[pos])
        a[position (first + i, n2)] = change[pos];
      if (++pos == 2 * step)
        pos = step;
    }

  delete[] change;
  return res;
}
