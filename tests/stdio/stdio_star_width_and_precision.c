#include "test.h"
int main(void) { printf("[%*d] [%*d] [%-*d] [%*s] [%.*s] [%.*s] [%*.*s]", 5, 42, -5, 42, 4, 7, 3, "x", 2, "abc", -1, "abc", 4, 1, "abc"); return 0; }
