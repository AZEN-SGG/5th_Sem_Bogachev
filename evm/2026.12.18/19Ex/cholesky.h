#ifndef CHOLESKY_H
#define CHOLESKY_H

#include <cfloat>
#include <cmath>
#include <cstddef>

#include "comp_status.h"

#define SQRT_DBL_MIN 1.4916681462400413e-154

comp_status cholesky_method (const size_t n, double *a, double *b, double *d,
                             double *e, const double eps, const double norm,
                             size_t *iterations);

#endif
