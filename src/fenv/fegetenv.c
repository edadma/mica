/* fegetenv: stores the current floating-point environment in *envp (C17 §7.6.4.1) — the one there is,
   rounding to nearest with no flag set — and succeeds (0). */
#include <fenv.h>

int fegetenv(fenv_t *envp)
{
    envp->__round = FE_TONEAREST;
    return 0;
}
