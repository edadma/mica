// C11's small headers and names. stdalign.h (§7.15): alignas and alignof are the keywords, on objects
// and members and of types, and __alignas_is_defined and __alignof_is_defined are 1 in #if.
// stdnoreturn.h (§7.23): noreturn is _Noreturn, so a noreturn function ends the program. assert.h
// (§7.2p3): static_assert is _Static_assert whatever NDEBUG says (assert(0) is nothing here), at file
// scope and in a block.
// stddef.h (§7.19p2): max_align_t is an object type whose alignment, 1, is every type's, and which
// holds a long double in a long double's bytes.
#define NDEBUG
#include <assert.h>
#include "test.h"
#include <stdalign.h>
#include <stdnoreturn.h>
#include <stddef.h>
static_assert(sizeof(char) == 1, "file scope");
#if __alignas_is_defined == 1 && __alignof_is_defined == 1
static const int both = 1;
#else
static const int both = 0;
#endif
static alignas(int) char c = 'c';
static alignas(8 / 8) long l = 5;
static max_align_t m;
noreturn static void stop(int s) { fflush(stdout); exit(s); }
struct s { char a; alignas(long) char b; };
int main(void) {
    static_assert(alignof(max_align_t) == 1, "block scope");
    *(long double *)&m = 2.5;
    pd(both); pd(c); pd((int)l); pd((int)(*(long double *)&m * 2));
    pu(alignof(max_align_t)); pu(alignof(long double)); pu(alignof(char)); pu(alignof(struct s)); pu(sizeof(struct s));
    pu(sizeof(max_align_t) == sizeof(long double)); pu(alignof(int[3]));
    putchar('.'); nl();
    assert(0);
    stop(5);
}
