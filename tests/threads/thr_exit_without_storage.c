// thrd_exit in a program that made no key of thread-specific storage (so links no table of it) ends
// the program as exit(EXIT_SUCCESS) would, whatever its argument (EXIT_FAILURE here): the atexit
// function runs, what stdout holds is flushed, the status is 0, and nothing after the call runs. A
// function ending in thrd_exit may be declared _Noreturn.
#include <threads.h>
#include "test.h"
static void bye(void) { ps("atexit"); nl(); }
static _Noreturn void end(void) { thrd_exit(EXIT_FAILURE); }
int main(void) {
    atexit(bye);
    ps("unflushed");
    end();
}
