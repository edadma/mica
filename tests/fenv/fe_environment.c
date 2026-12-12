/* The environment functions (C17 §7.6.4) over the one environment: fegetenv stores it and fesetenv
   and feupdateenv take it back (0); feholdexcept saves it, leaves no flag set and installs non-stop
   mode (0), and feupdateenv ends the hold (0); FE_DFL_ENV is accepted by both and is what fegetenv
   stores, byte for byte; fegetround is FE_TONEAREST through all of it, and a refused fesetround inside
   a hold changes nothing either. */
#include <fenv.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    fenv_t env, held, again;

    memset(&env, 0x5a, sizeof env);
    memset(&held, 0xa5, sizeof held);
    memset(&again, 0x3c, sizeof again);

    printf("fegetenv %d", fegetenv(&env));
    printf(" fesetenv %d", fesetenv(&env));
    printf(" feupdateenv %d", feupdateenv(&env));
    printf(" the default %d\n", memcmp(&env, FE_DFL_ENV, sizeof env) == 0);

    printf("feholdexcept %d", feholdexcept(&held));
    printf(" test %d", fetestexcept(FE_ALL_EXCEPT));
    printf(" as fegetenv %d", memcmp(&held, &env, sizeof env) == 0);
    printf(" fesetround(1) %d", fesetround(1) != 0);
    printf(" feupdateenv %d", feupdateenv(&held));
    printf(" to nearest %d\n", fegetround() == FE_TONEAREST);

    printf("feholdexcept %d", feholdexcept(&held));
    printf(" fesetenv %d", fesetenv(&held));
    printf(" test %d\n", fetestexcept(FE_ALL_EXCEPT));

    printf("fesetenv(FE_DFL_ENV) %d", fesetenv(FE_DFL_ENV));
    printf(" feupdateenv(FE_DFL_ENV) %d", feupdateenv(FE_DFL_ENV));
    printf(" to nearest %d", fegetround() == FE_TONEAREST);
    printf(" fegetenv %d", fegetenv(&again));
    printf(" the default %d\n", memcmp(&again, FE_DFL_ENV, sizeof again) == 0);
    return 0;
}
