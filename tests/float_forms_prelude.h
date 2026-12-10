#include <math.h>
#include <errno.h>
static int bad;
volatile double xs[] = { 0.75, -2.5, 1e-40, 100.0, 0.0, -0.0, 3.0e38, HUGE_VAL };
static void one(const char *name, float (*f)(float), double (*d)(double), long double (*l)(long double)) {
    int i, ea, eb, ec;
    for (i = 0; i < 8; i++) {
        float a; double b; long double c;
        errno = 0; a = f((float)xs[i]); ea = errno;
        errno = 0; b = d(xs[i]); eb = errno;
        errno = 0; c = l(xs[i]); ec = errno;
        if (memcmp(&a, &b, 4) || memcmp(&a, &c, 4) || ea != eb || ea != ec) { bad++; printf("%s differs at %d\n", name, i); }
    }
}
static void two(const char *name, float (*f)(float, float), double (*d)(double, double), long double (*l)(long double, long double), double y) {
    int i, ea, eb, ec;
    for (i = 0; i < 8; i++) {
        float a; double b; long double c;
        errno = 0; a = f((float)xs[i], (float)y); ea = errno;
        errno = 0; b = d(xs[i], y); eb = errno;
        errno = 0; c = l(xs[i], y); ec = errno;
        if (memcmp(&a, &b, 4) || memcmp(&a, &c, 4) || ea != eb || ea != ec) { bad++; printf("%s differs at %d\n", name, i); }
    }
}
#define ONE(fn) one(#fn, fn##f, fn, fn##l)
#define TWO(fn, y) two(#fn, fn##f, fn, fn##l, y)

