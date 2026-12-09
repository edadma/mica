// The twelve classes of ctype.h by name, beside other members of a set; a name no class has makes the
// set hold nothing.
#include "test.h"
#include "posix_prelude.h"
#include "fnmatch_prelude.h"
int main(void) {
    m("[[:alpha:]]", "q", 0); m("[[:alpha:]]", "1", 0); m("[[:digit:]x]", "7", 0); m("[[:digit:]x]", "x", 0); m("[[:upper:]]", "a", 0); nl();
    m("[[:space:]]", " ", 0); m("[[:xdigit:]]", "F", 0); m("[[:xdigit:]]", "g", 0); m("[[:punct:]]", "!", 0); m("[[:alnum:]]", "_", 0); nl();
    m("[[:blank:]]", "\t", 0); m("[[:cntrl:]]", "\x7f", 0); m("[[:graph:]]", " ", 0); m("[[:lower:]]", "z", 0); m("[[:print:]]", " ", 0); nl();
    m("[[:foo:]]", "f", 0); m("[![:digit:]]", "a", 0); m("[![:digit:]]", "5", 0); m("[[:alpha", "[", 0); nl();
    return 0;
}
