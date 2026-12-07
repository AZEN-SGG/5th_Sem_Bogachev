#include "solve.h"
#include "thread.h"

#include <cstdio>
#include <new>

struct Run
{
  int len = 0;
  double max = 0;
};

struct Sequence
{
  Run best, tail;
  double prev = 0, last = 0;
};

struct Part
{
  Sequence seq;
  double first[2];
  Run prefix;
  int n = 0;
};

static void
keep_best (Run *best, Run run)
{
  if (run.len >= 3 && run.len > best->len)
    *best = run;
}

static void
append (Sequence *s, double x)
{
  Run *r = &s->tail;
  if (r->len >= 2)
    {
      double sum = s->last + x;
      if (s->prev < sum || s->prev > sum)
        {
          r->len = 1;
          r->max = s->last;
        }
    }

  if (r->len == 0 || x > r->max)
    r->max = x;
  ++r->len;
  keep_best (&s->best, *r);
  s->prev = s->last;
  s->last = x;
}

static int
read_part (const char *name, Part *part)
{
  FILE *fp = fopen (name, "r");
  if (!fp)
    return ERROR_OPEN;

  double x;
  int ret;
  while ((ret = fscanf (fp, "%lf", &x)) == 1)
    {
      if (part->n < 2)
        part->first[part->n] = x;
      ++part->n;
      append (&part->seq, x);
      if (part->seq.tail.len == part->n)
        part->prefix = part->seq.tail;
    }

  int res = ret == EOF && !ferror (fp) ? SUCCESS : ERROR_READ;
  if (fclose (fp))
    res = ERROR_READ;
  return res;
}

static Run
longest_run (const Part *parts, int p)
{
  Sequence s;
  for (int i = 0; i < p; ++i)
    {
      const Part *part = parts + i;
      for (int k = 0; k < 2 && k < part->n; ++k)
        append (&s, part->first[k]);
      if (part->n <= 2)
        continue;

      s.tail.len += part->prefix.len - 2;
      if (part->prefix.max > s.tail.max)
        s.tail.max = part->prefix.max;
      keep_best (&s.best, s.tail);
      keep_best (&s.best, part->seq.best);

      if (part->prefix.len < part->n)
        s.tail = part->seq.tail;
      s.prev = part->seq.prev;
      s.last = part->seq.last;
    }
  return s.best;
}

static int
count_greater (const char *name, double value)
{
  FILE *fp = fopen (name, "r");
  if (!fp)
    return ERROR_OPEN;

  double x;
  int ret, res = 0;
  while ((ret = fscanf (fp, "%lf", &x)) == 1)
    if (x > value)
      ++res;
  if (ret != EOF || ferror (fp))
    res = ERROR_READ;
  if (fclose (fp))
    res = ERROR_READ;
  return res;
}

int
t17_solve (const char *filename, int m, int p)
{
  static Part *parts = nullptr;
  static Run best;
  int res = 0;

  if (m == 1)
    parts = new (std::nothrow) Part[p];
  reduce_sum (p);

  if (!parts)
    res = ERROR_MEM;
  else if (!filename)
    res = ERROR_ARGS;
  else
    res = read_part (filename, parts + m - 1);
  reduce_sum (p, &res);

  if (m == 1)
    {
      if (res >= 0)
        best = longest_run (parts, p);
      delete[] parts;
      parts = nullptr;
    }
  reduce_sum (p);

  if (res >= 0 && best.len > 0)
    res = count_greater (filename, best.max);
  reduce_sum (p, &res);
  return res;
}
