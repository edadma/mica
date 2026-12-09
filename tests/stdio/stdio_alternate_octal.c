// `#o` makes the first digit a 0, adding one only when there is not one already — even for 0 at
// precision 0.
#include "test.h"
int main(void) { printf("[%#o] [%#o] [%#o] [%#.0o] [%#.3o] [%#.4o] [%#5o] [%#-5o] [%#05o] [%#o]", 8u, 0u, 1u, 0u, 8u, 8u, 8u, 8u, 8u, (unsigned)UINT16_MAX); return 0; }
