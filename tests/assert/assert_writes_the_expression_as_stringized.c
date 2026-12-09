// The expression is written as the preprocessor spells `#expr`: white space between tokens one space,
// a string literal's quotes and backslashes kept, and a macro in it unexpanded (C99 §6.10.3.2).
#include "test.h"
#include <assert.h>
#define LIMIT 2
int main(void) {
    const char *s = "x\n";
    assert(strcmp(s,   "x\n") == 0 && LIMIT   >  3);
    return 0;
}
