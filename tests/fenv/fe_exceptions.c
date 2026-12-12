/* The exception functions (C17 §7.6.2) where no exception is supported: feclearexcept, feraiseexcept
   and fesetexceptflag succeed (0) for 0 and FE_ALL_EXCEPT, which is 0 — nothing to clear, raise or
   set — and refuse (nonzero) any other argument, which names no supported exception; fegetexceptflag
   stores the empty state for 0 and leaves *flagp alone when it refuses; fetestexcept finds nothing
   set whatever it is asked, before and after a refused raise; a stored state sets back. */
#include <fenv.h>
#include <limits.h>
#include <stdio.h>

static const int args[] = {0, FE_ALL_EXCEPT, 1, -1, 0x400, 0x20, INT_MAX, INT_MIN};
static const char *const names[] = {"0", "FE_ALL_EXCEPT", "1", "-1", "0x400", "0x20", "INT_MAX", "INT_MIN"};

int main(void)
{
    unsigned i;
    fexcept_t f;

    for (i = 0; i < sizeof args / sizeof args[0]; i++) {
        int e = args[i];
        int got;

        printf("%-13s clear %d raise %d test %d", names[i], feclearexcept(e) != 0, feraiseexcept(e) != 0, fetestexcept(e));
        f = 0x5a;
        got = fegetexceptflag(&f, e);
        printf(" getflag %d (flag %d)", got != 0, f);
        printf(" setflag %d", fesetexceptflag(&f, e) != 0);
        printf(" test all %d\n", fetestexcept(FE_ALL_EXCEPT));
    }

    f = 0x5a;
    printf("get and set back %d", fegetexceptflag(&f, FE_ALL_EXCEPT));
    printf(" %d", fesetexceptflag(&f, FE_ALL_EXCEPT));
    printf(" test %d %d\n", fetestexcept(FE_ALL_EXCEPT), fetestexcept(-1));
    return 0;
}
