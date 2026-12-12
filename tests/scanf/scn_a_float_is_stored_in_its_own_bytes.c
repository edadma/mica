// `%f` stores a float, sizeof(float) bytes, and `%lf` a double, and neither touches a byte beside
// its object (C99 §7.19.6.2p12), whatever long's width: the bytes before and after stay as they were
// set, and of two floats side by side each keeps its value whichever is stored first, as the float
// after them does. Each line: sscanf's answer, the values read, and the bytes or the neighbour kept.
#include "test.h"
static void eol(void) { putchar('.'); nl(); }
static uint16_t changed(const unsigned char *b, uint16_t n) { uint16_t k, c = 0; for (k = 0; k < n; k++) c += b[k] != 0xA5; return c; }
int main(void) {
    struct { unsigned char before[sizeof(float)]; float f; unsigned char after[2 * sizeof(double)]; } s;
    struct { unsigned char before[sizeof(double)]; double d; unsigned char after[2 * sizeof(double)]; } t;
    float a[3];
    memset(&s, 0xA5, sizeof s);
    pd(sscanf("1.5", "%f", &s.f)); pd(s.f == 1.5f); pu(changed(s.before, sizeof s.before) + changed(s.after, sizeof s.after)); eol();
    memset(&t, 0xA5, sizeof t);
    pd(sscanf("-2.25", "%lf", &t.d)); pd(t.d == -2.25); pu(changed(t.before, sizeof t.before) + changed(t.after, sizeof t.after)); eol();
    a[0] = a[1] = a[2] = 9.0f;
    pd(sscanf("2.5 -0.25", "%f%f", &a[0], &a[1])); pd(a[0] == 2.5f); pd(a[1] == -0.25f); pd(a[2] == 9.0f); eol();
    a[0] = a[1] = a[2] = 9.0f;
    pd(sscanf("2.5 -0.25", "%f%f", &a[1], &a[0])); pd(a[1] == 2.5f); pd(a[0] == -0.25f); pd(a[2] == 9.0f); eol();
    return 0;
}
