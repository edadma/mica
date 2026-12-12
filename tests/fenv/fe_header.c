/* fenv.h itself (C17 §7.6), included first and alone, then again: fenv_t and fexcept_t are types;
   FE_TONEAREST is the one rounding macro, a nonnegative integer constant expression, and the other
   three are not defined (§7.6p8); no exception macro is defined, since none is supported (§7.6p6),
   so FE_ALL_EXCEPT, their OR, is 0 and usable in #if; FE_DFL_ENV is a const fenv_t *, the same each
   time. #pragma STDC FENV_ACCESS, at file scope and opening a block, and its _Pragma form, are
   accepted and change nothing (§7.6.1). */
#include <fenv.h>
#include <fenv.h>

#pragma STDC FENV_ACCESS ON

#if defined(FE_DIVBYZERO) || defined(FE_INEXACT) || defined(FE_INVALID) || defined(FE_OVERFLOW) || \
    defined(FE_UNDERFLOW)
#error "fenv.h names an exception it does not support"
#endif
#if defined(FE_DOWNWARD) || defined(FE_UPWARD) || defined(FE_TOWARDZERO)
#error "fenv.h names a rounding direction it does not support"
#endif
#if !defined(FE_TONEAREST) || !defined(FE_ALL_EXCEPT) || !defined(FE_DFL_ENV)
#error "a name of fenv.h is not defined"
#endif
#if FE_ALL_EXCEPT != 0
#error "FE_ALL_EXCEPT is not 0"
#endif
#if FE_TONEAREST < 0
#error "FE_TONEAREST is negative"
#endif

#include <float.h>
#include <stdio.h>

_Pragma("STDC FENV_ACCESS OFF")

static fenv_t saved;
static fexcept_t flags;
static const fenv_t *const dfl = FE_DFL_ENV;
static const int round_case[FE_TONEAREST + 1] = {[FE_TONEAREST] = 7};

int main(void)
{
#pragma STDC FENV_ACCESS DEFAULT
    printf("FE_DFL_ENV is a const fenv_t * %d\n", _Generic(FE_DFL_ENV, const fenv_t *: 1, default: 0));
    printf("FE_DFL_ENV the same each time %d\n", dfl == FE_DFL_ENV);
    printf("FE_TONEAREST and FE_ALL_EXCEPT are int %d %d\n", _Generic(FE_TONEAREST, int: 1, default: 0),
        _Generic(FE_ALL_EXCEPT, int: 1, default: 0));
    printf("FE_TONEAREST a constant expression %d\n", round_case[FE_TONEAREST]);
    printf("fenv_t and fexcept_t are object types %d %d\n", sizeof saved >= 1, sizeof flags >= 1);
    printf("FLT_ROUNDS %d\n", FLT_ROUNDS);
    return 0;
}
