/* What complex.h's members share. */
#ifndef __YALIBC_COMPLEX_INTERNAL_H
#define __YALIBC_COMPLEX_INTERNAL_H

#include <complex.h>

/* x^y for a finite nonzero x and a finite y, log x and y log x carried as pairs (__yalibc_cpow_k.c). */
double complex __yalibc_cpow_k(double xr, double xi, double yr, double yi);

#endif
