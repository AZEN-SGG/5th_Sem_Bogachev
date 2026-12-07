#include "solve.h"
#include "thread.h"

#include <cstdio>

int
t13_solve (const char *filename, int m, int p)
{
  if (p <= 0)
    return ERROR_ARGS;

  FILE *fp = nullptr;
  int best = 0, len = 0, res = 0;
  double x, prev = 0, value = 0;

  if (!filename || m < 1 || m > p)
    best = ERROR_ARGS;
  else if (!(fp = fopen (filename, "r")))
    best = ERROR_OPEN;
  else
    {
      while (fscanf (fp, "%lf", &x) == 1)
        {
          if (len == 0 || x < prev || x > prev)
            len = 1;
          else
            ++len;
          if (len > best)
            {
              best = len;
              value = x;
            }
          prev = x;
        }
      if (!feof (fp) || ferror (fp))
        best = ERROR_READ;
      if (fclose (fp))
        best = ERROR_READ;
    }

  reduce_result (p, &best, &value, m);

  if (best < 0)
    res = best;
  else if (best > 0)
    {
      if (!(fp = fopen (filename, "r")))
        res = ERROR_OPEN;
      else
        {
          while (fscanf (fp, "%lf", &x) == 1)
            if (x > value)
              ++res;
          if (!feof (fp) || ferror (fp))
            res = ERROR_READ;
          if (fclose (fp))
            res = ERROR_READ;
        }
    }

  reduce_result (p, &res);
  return res;
}
