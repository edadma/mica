/* fesetexceptflag: sets the flags excepts names to the states *flagp holds (C17 §7.6.2.4). None is
   supported, so 0 — nothing to set, *flagp unread — succeeds and any other argument, naming none of
   them, is refused (1). */
#include <fenv.h>

int fesetexceptflag(const fexcept_t *flagp, int excepts)
{
    (void)flagp;
    return excepts != 0;
}
