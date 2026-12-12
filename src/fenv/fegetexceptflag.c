/* fegetexceptflag: stores in *flagp the state of the exception flags excepts names (C17 §7.6.2.2).
   None is supported: for 0 the empty state, 0, is stored and the call succeeds; any other argument
   names none of them and is refused (1) with *flagp untouched. */
#include <fenv.h>

int fegetexceptflag(fexcept_t *flagp, int excepts)
{
    if (excepts != 0)
        return 1;
    *flagp = 0;
    return 0;
}
