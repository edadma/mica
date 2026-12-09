// Precision 0 on the value 0 prints no digits, and the field is still padded to its width.
#include "test.h"
int main(void) { printf("[%.0d] [%5.0d] [%-5.0u] [%.0x] [%.0X] [%.0o] [%.d] [%.0d]", 0, 0, 0u, 0u, 0u, 0u, 0, 1); return 0; }
