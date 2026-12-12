/* The environment FE_DFL_ENV points at (C17 §7.6p8): the one there is, rounding to nearest with no
   flag set — what a program starts in. */
#include <fenv.h>

const fenv_t __yalibc_fe_dfl_env = {FE_TONEAREST};
