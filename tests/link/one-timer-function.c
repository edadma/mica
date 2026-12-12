/* A program calling one timer function links that function's member and the timers' shared one,
   and none of the other timer functions: one-timer-function.links names them. */
#include <time.h>

int main(void) {
    return timer_getoverrun(1) == -1 ? 0 : 1;
}
