/* at_quick_exit: registers func to be called by quick_exit, the last registered first (C11 §7.22.4.3,
   §7.22.4.7); 32 may be registered, as C11 asks at least, and a 33rd is refused with a nonzero answer.
   The list is apart from atexit's, which quick_exit does not call. A function registered while
   quick_exit calls them is called next, after those already called (§7.22.4.7p3). The first
   registration hands quick_exit the runner through __yalibc_quick_exit_hook, so a program that registers
   nothing links none of this. */
#include <stdlib.h>

#define SLOTS 32

extern void (*__yalibc_quick_exit_hook)(void);

static void (*handlers[SLOTS])(void);
static unsigned char count;

static void run(void)
{
    while (count)
        handlers[--count]();
}

int at_quick_exit(void (*func)(void))
{
    if (count == SLOTS)
        return 1;
    handlers[count++] = func;
    __yalibc_quick_exit_hook = run;
    return 0;
}
