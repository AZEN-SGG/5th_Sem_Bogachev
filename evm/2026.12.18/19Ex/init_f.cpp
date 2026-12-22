#include "init_f.h"

double
f1 (int n, int i, int j)
{
  return n - MAX (i, j) + 1;
}

double
f2 (int n, int i, int j)
{
  (void)n;
  if (i == j)
    return 2;

  return abs (i - j) == 1 ? -1 : 0;
}

double
f3 (int n, int i, int j)
{
  if (i == n)
    return j;
  if (j == n)
    return i;

  return i == j ? 1 : 0;
}

double
f4 (int n, int i, int j)
{
  (void)n;
  return 1. / (i + j - 1);
}
