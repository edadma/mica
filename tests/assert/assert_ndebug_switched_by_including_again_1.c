// `NDEBUG` defined before an inclusion makes `assert` nothing, and the next inclusion with it
// undefined makes it check again (C99 §7.2p1): one file asserting with it off, on and off again
// counts two evaluations.
#include "test.h"
#include <assert.h>
static int n;
static int bump(void) { n++; return 1; }
static void on1(void) { assert(bump()); }
#define NDEBUG
#include <assert.h>
static void off(void) { assert(bump()); assert(0); }
#undef NDEBUG
#include <assert.h>
static void on2(void) { assert(bump()); }
int main(void) { on1(); off(); on2(); pd(n); nl(); return 0; }
