/* fesetenv: establishes the environment *envp, one fegetenv or feholdexcept stored or FE_DFL_ENV
   (C17 §7.6.4.3). Each is the one environment there is, already in place, so it is established (0). */
#include <fenv.h>

int fesetenv(const fenv_t *envp)
{
    (void)envp;
    return 0;
}
