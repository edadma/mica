// `-` beats `0`, and a precision turns `0` off for an integer conversion, whichever order they come in.
#include "test.h"
int main(void) { printf("[%-05d] [%0-5d] [%-05x] [%0-5u] [%05.2d] [%-05.2d] [%05.0d] [%0*d] [%0-*d]", 3, 3, 10u, 3u, 3, 3, 0, 4, 9, -4, 9); return 0; }
