// A precision lets `%s` read an array that has no NUL, up to the precision (C99 §7.19.6.1p8).
#include "test.h"
int main(void) {
    char raw[3] = { 'x', 'y', 'z' };
    printf("[%.3s] [%.2s] [%-5.3s]", raw, raw, raw);
    return 0;
}
