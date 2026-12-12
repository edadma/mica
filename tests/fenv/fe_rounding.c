/* The rounding functions (C17 §7.6.3) with one direction: fegetround answers FE_TONEAREST;
   fesetround establishes FE_TONEAREST (0) and refuses (nonzero) every other value — the other three
   directions' usual numbers, a negative one, a large one — leaving the direction to nearest, as
   fegetround and FLT_ROUNDS (§5.2.4.2.2p8, 1) both still say after each refusal. */
#include <fenv.h>
#include <float.h>
#include <limits.h>
#include <stdio.h>

static const int args[] = {FE_TONEAREST, 1, 2, 3, -1, 0x400, 0xc00, INT_MAX, INT_MIN};
static const char *const names[] = {"FE_TONEAREST", "1", "2", "3", "-1", "0x400", "0xc00", "INT_MAX", "INT_MIN"};

int main(void)
{
    unsigned i;

    printf("fegetround is FE_TONEAREST %d, FLT_ROUNDS %d\n", fegetround() == FE_TONEAREST, FLT_ROUNDS);
    for (i = 0; i < sizeof args / sizeof args[0]; i++) {
        int r = fesetround(args[i]);

        printf("fesetround(%s) %d: to nearest %d, FLT_ROUNDS %d\n", names[i], r != 0, fegetround() == FE_TONEAREST,
            FLT_ROUNDS);
    }
    printf("again %d %d\n", fesetround(fegetround()), fegetround() == FE_TONEAREST);
    return 0;
}
