#include "test.h"
int main(void) { printf("[%hd] [%hd] [%hi] [%hu] [%hx] [%hX] [%ho] [%-6hd] [%.3hu]", -5, (int)INT16_MIN, 32767, (unsigned)UINT16_MAX, 0xbeefu, 0xbeefu, 8u, -7, 4u); return 0; }
