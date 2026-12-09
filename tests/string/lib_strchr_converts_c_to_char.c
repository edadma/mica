#include "test.h"
int main(void) {
    const char *s = "ab\xE9";
    pp(strchr(s, 256 + 'b'), s); pp(strchr(s, 0xE9), s); pp(strchr(s, -23), s); pp(strchr(s, 256), s);
    nl();
    return 0;
}
