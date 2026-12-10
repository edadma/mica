// static_assert is _Static_assert (C11 §7.2p3, §6.7.10p2): an assertion whose constant is 0 is a
// constraint violation, and the program is refused.
#include <assert.h>
static_assert(sizeof(int) == 3, "int is never 3 bytes");
int main(void) { return 0; }
