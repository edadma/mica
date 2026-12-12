/* Included by each member of the core that is a long double function computed by its double one —
   sinl and its fellows, strtold, wcstold, nexttoward, nexttowardf and complex.h's l functions — and by
   nothing else. Such a member is right only where long double has double's format, so compiling one
   for a target where it has not is an error here, at the member a port then supplies in its own
   version; a port's member of the same name takes the core's place and never meets this. The
   significand and both exponent limits are compared, not the sizes: a long double may be padded. */
#ifndef __YALIBC_LDBL_IS_DBL_H
#define __YALIBC_LDBL_IS_DBL_H

#include <float.h>

_Static_assert(LDBL_MANT_DIG == DBL_MANT_DIG && LDBL_MAX_EXP == DBL_MAX_EXP && LDBL_MIN_EXP == DBL_MIN_EXP,
               "this port's long double is wider than double: supply this member");

#endif
