/* tgmath/'s program on the host as a compiler with no complex types has it (__STDC_NO_COMPLEX__):
   tgmath.h without complex.h and without the complex arms. */
#define __STDC_NO_COMPLEX__ 1
#include "tgmath/tg_gamma.c"
