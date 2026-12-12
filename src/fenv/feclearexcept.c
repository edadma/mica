/* feclearexcept: clears the supported exceptions excepts names (C17 §7.6.2.1). None is supported, so
   0 — nothing to clear — succeeds and any other argument, naming none of them, is refused (1). */
#include <fenv.h>

int feclearexcept(int excepts)
{
    return excepts != 0;
}
