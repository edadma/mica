#include "test.h"
int main(void) { printf("[%+ld] [% ld] [%+ld] [%-12ld] [%012ld] [%.12ld] [%#lx] [%#lX] [%#lo] [%#.0lo] [%15.12lx] [%-+12li] [%.0ld] [%.0lu]", 70000L, 70000L, -70000L, (long)INT32_MIN, (long)INT32_MIN, -5L, 0xABCDEF01ul, 0xABCDEF01ul, 0x10000ul, 0ul, 0xFFFFFul, 123456L, 0L, 0ul); return 0; }
