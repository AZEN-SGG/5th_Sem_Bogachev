#ifndef SOLVE_H
#define SOLVE_H

#include <cstddef>
#include <ctime>

#include "cholesky.h"
#include "rotation.h"

comp_status t19_solve (const size_t n, double *a, double *x, double *work,
                       const double eps, const double norm,
                       size_t *iterations, double *t1, double *t2);

#endif
