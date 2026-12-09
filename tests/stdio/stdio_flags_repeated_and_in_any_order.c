#include "test.h"
int main(void) { printf("[%--5d] [%00005d] [%#-#08x] [%0+-+5d] [%  d]", 1, 1, 10u, 1, 1); return 0; }
