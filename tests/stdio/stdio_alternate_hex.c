#include "test.h"
int main(void) { printf("[%#x] [%#X] [%#x] [%#6x] [%#-6x] [%#06x] [%#.4x] [%#x] [%#.0x] [%#5.0x]", 255u, 255u, 0u, 255u, 255u, 255u, 255u, (unsigned)UINT16_MAX, 0u, 0u); return 0; }
