#include "solve.h"
#include "thread.h"

#include <cfloat>
#include <cstdio>

static bool
is_finite (double x)
{
  return x >= -DBL_MAX && x <= DBL_MAX;
}

int
t8_solve (const char *filename, int m, int p)
{
  FILE *fp = nullptr;
  double a_before = 0, a_curr = 0;
  bool first = true, growing = false;
  int res = 0;

  if (p <= 0)
    return ERROR_ARGS;

  if (filename == nullptr || m < 1 || m > p)
    res = ERROR_ARGS;
  else
    {
      fp = fopen (filename, "r");
      if (!fp)
        res = ERROR_OPEN;
    }

  if (fp)
    {
      while (fscanf (fp, "%lf", &a_curr) == 1)
        {
          if (!is_finite (a_curr))
            {
              res = ERROR_READ;
              break;
            }

          if (!first)
            {
              if (a_curr > a_before)
                {
                  if (!growing)
                    ++res;
                  growing = true;
                }
              else
                growing = false;
            }

          a_before = a_curr;
          first = false;
        }

      if (ferror (fp) || !feof (fp))
        res = ERROR_READ;
      if (fclose (fp) != 0)
        res = ERROR_READ;
    }

  reduce_sum (p, &res);
  return res;
}
