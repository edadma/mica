/* feupdateenv: saves the raised exceptions, installs the environment *envp and raises the saved ones
   again (C17 §7.6.4.4). No exception is ever raised and *envp is the one environment there is, so
   every step succeeds (0). */
#include <fenv.h>

int feupdateenv(const fenv_t *envp)
{
    (void)envp;
    return 0;
}
