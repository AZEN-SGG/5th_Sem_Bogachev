#ifndef MATRIX_H
#define MATRIX_H

#include <cmath>
#include <cstddef>

double get_matrix_norm (const size_t n, const double *a, double *trace,
                        double *sum);

void get_residuals (const size_t n, const double *x, const double norm,
                    const double trace, const double sum, double *r1,
                    double *r2);

#endif
