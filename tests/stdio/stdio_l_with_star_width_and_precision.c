#include "test.h"
int main(void) { printf("[%*ld] [%-*lu] [%.*lx] [%*.*ld]", 12, -70000L, 12, 4294967295ul, 10, 0xFFFFul, -14, 3, 7L); return 0; }
