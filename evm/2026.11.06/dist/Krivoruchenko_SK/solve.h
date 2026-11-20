#ifndef SOLVE_H
#define SOLVE_H

#include <cmath>
#include <cstddef>

#include "cholesky.h"
#include "comp_status.h"
#include "matrix.h"
#include "thread.h"

comp_status t5_solve (const size_t n, const size_t m, const size_t p,
                      const size_t c, double *a, double *b, int *d,
                      double *work, thread_shared *shared,
                      thread_data *args, pthread_t *threads);

#endif
