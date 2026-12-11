// call_once calls its function the first time a flag is given and never again through it, whatever
// function a later call names; another flag calls again, once. A flag in automatic storage set to
// ONCE_FLAG_INIT works as a static one does. A call of call_once with the same flag from within the
// function calls nothing (the flag is marked first); with another flag, its function once.
#include <threads.h>
#include "test.h"
static void eol(void) { putchar('.'); nl(); }
static int a, b, c;
static once_flag f = ONCE_FLAG_INIT, g = ONCE_FLAG_INIT, h = ONCE_FLAG_INIT, k = ONCE_FLAG_INIT;
static void fa(void) { a++; }
static void fb(void) { b++; }
static void fc(void) { c++; }
static void again(void) { c += 10; call_once(&h, again); call_once(&k, fc); call_once(&k, fc); }
int main(void) {
    once_flag local = ONCE_FLAG_INIT;
    call_once(&f, fa); pd(a); pd(b); eol();
    call_once(&f, fa); call_once(&f, fb); pd(a); pd(b); eol();
    call_once(&g, fb); call_once(&g, fb); pd(a); pd(b); eol();
    call_once(&local, fa); call_once(&local, fa); pd(a); eol();
    call_once(&h, again); call_once(&h, again); pd(c); eol();
    return 0;
}
