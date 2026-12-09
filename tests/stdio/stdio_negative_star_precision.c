// A negative `*` precision is taken as if there were none (C99 §7.19.6.1p5).
#include "test.h"
int main(void) { printf("[%.*d] [%.*s] [%0*.*d] [%.*x]", -1, 7, -3, "abc", 5, -1, 42, -2, 0u); return 0; }
