// `+` and space give a sign to signed conversions only.
#include "test.h"
int main(void) { printf("[%+u] [% u] [%+x] [% X] [%+o] [%+c] [% s]", 5u, 5u, 255u, 255u, 8u, 'c', "s"); return 0; }
