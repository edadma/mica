// float.h's nine C11 macros (§5.2.4.2.2p11), worked from the formats: *_DECIMAL_DIG is
// ceil(1 + p log10 2) for a significand of p bits, 9 for binary32's 24 and 17 for binary64's 53; each
// type has subnormal numbers (*_HAS_SUBNORM 1); *_TRUE_MIN is the least positive one, 2^-149 and
// 2^-1074, which is *_MIN * *_EPSILON, greater than 0, and halved rounds to 0 (the tie goes to the even
// 0). Each type's values, printed with *_DECIMAL_DIG digits and read back, are themselves. Under
// a binary32 `double` both it and long double are binary32, so their macros are float's.
#include "test.h"
#include <float.h>
static void eol(void) { putchar('.'); nl(); }
int main(void) {
    volatile float f = FLT_TRUE_MIN;
    volatile double d = DBL_TRUE_MIN;
    volatile long double l = LDBL_TRUE_MIN;
    const float fs[] = { 0.1f, 1.0f / 3, FLT_MAX, FLT_MIN, FLT_TRUE_MIN, 3 * FLT_TRUE_MIN, 16777215.0f };
    const double ds[] = { 0.1, 1.0 / 3, DBL_MAX, DBL_MIN, DBL_TRUE_MIN, 3 * DBL_TRUE_MIN, 9007199254740991.0 };
    const long double ls[] = { 0.1L, 1.0L / 3, LDBL_MAX, LDBL_TRUE_MIN };
    char b[40];
    int i;
    pd(FLT_DECIMAL_DIG); pd(DBL_DECIMAL_DIG); pd(LDBL_DECIMAL_DIG);
    pd(FLT_HAS_SUBNORM); pd(DBL_HAS_SUBNORM); pd(LDBL_HAS_SUBNORM); eol();
    printf("%.9g %.17g %.17Lg\n", FLT_TRUE_MIN, DBL_TRUE_MIN, LDBL_TRUE_MIN);
    pd(f == FLT_MIN * FLT_EPSILON); pd(f > 0); pd(f / 2 == 0); pd(f / 2 * 2 == 0);
    pd(d == DBL_MIN * DBL_EPSILON); pd(d > 0); pd(d / 2 == 0); pd(d / 2 * 2 == 0);
    pd(l == LDBL_MIN * LDBL_EPSILON); pd(l > 0); pd(l / 2 == 0); eol();
    for (i = 0; i < 7; i++) {
        sprintf(b, "%.*g", FLT_DECIMAL_DIG, fs[i]);
        pd(strtof(b, NULL) == fs[i]);
    }
    for (i = 0; i < 7; i++) {
        sprintf(b, "%.*g", DBL_DECIMAL_DIG, ds[i]);
        pd(strtod(b, NULL) == ds[i]);
    }
    for (i = 0; i < 4; i++) {
        sprintf(b, "%.*Lg", LDBL_DECIMAL_DIG, ls[i]);
        pd(strtold(b, NULL) == ls[i]);
    }
    eol();
    return 0;
}
