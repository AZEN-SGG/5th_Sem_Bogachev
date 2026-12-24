#ifndef PRODUCT_H
#define PRODUCT_H

#include <algorithm>
#include <cfloat>
#include <cmath>

#define SQRT_DBL_MIN 1.4916681462400413e-154

inline double
square (double x)
{
  return std::abs (x) < SQRT_DBL_MIN ? 0 : x * x;
}

inline double
product (double x, double y)
{
  double a = std::abs (x), b = std::abs (y);
  double v = std::min (a, b);
  if (v < SQRT_DBL_MIN)
    {
      double w = std::max (a, b);
      if (v <= 0 || w < SQRT_DBL_MIN
          || std::fma (v / SQRT_DBL_MIN, w, -SQRT_DBL_MIN) < 0)
        return 0;
    }
  return x * y;
}

inline double
quotient (double x, double y)
{
  double v = std::abs (x);
  if (v < DBL_MIN * DBL_MAX && v / DBL_MIN < std::abs (y))
    return 0;
  return x / y;
}

#endif
