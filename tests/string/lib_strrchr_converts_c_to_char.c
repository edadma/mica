#include "test.h"
int main(void) {
    const char *s = "\xE9" "a\xE9" "a";
    pp(strrchr(s, 256 + 'a'), s); pp(strrchr(s, -23), s); pp(strrchr(s, 0x1E9), s);
    nl();
    return 0;
}
