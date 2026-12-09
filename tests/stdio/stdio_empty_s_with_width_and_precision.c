// The empty string through every width and precision; a precision is a limit, never a length.
#include "test.h"
int main(void) { printf("[%s] [%3s] [%-3s] [%.0s] [%.5s] [%3.1s]", "", "", "", "", "", ""); return 0; }
