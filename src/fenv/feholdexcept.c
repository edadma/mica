/* feholdexcept: saves the environment in *envp, clears the flags and installs non-stop mode
   (C17 §7.6.4.2). There is no flag to clear and non-stop mode is the only mode, so it is installed
   and the call answers 0. */
#include <fenv.h>

int feholdexcept(fenv_t *envp)
{
    envp->__round = FE_TONEAREST;
    return 0;
}
