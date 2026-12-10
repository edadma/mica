// quick_exit with nothing registered ends the program with its status at once, as _Exit does: what
// stdout holds unflushed is lost, and the status is EXIT_FAILURE's (C11 §7.22.4.7p4).
#include "test.h"
int main(void) {
    ps("kept\n");
    fflush(stdout);
    ps("lost\n");
    quick_exit(EXIT_FAILURE);
}
