/* fetestexcept: the exception macros of the flags excepts names that are set, ORed (C17 §7.6.2.5).
   No exception is supported, so none is ever set: 0 whatever the argument. */
#include <fenv.h>

int fetestexcept(int excepts)
{
    (void)excepts;
    return 0;
}
