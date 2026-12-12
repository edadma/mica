/* feraiseexcept: raises the supported exceptions excepts names (C17 §7.6.2.3). None is supported, so
   0 — nothing to raise — succeeds and any other argument, naming none of them, is refused (1). */
#include <fenv.h>

int feraiseexcept(int excepts)
{
    return excepts != 0;
}
