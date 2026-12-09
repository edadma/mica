#include "test.h"
int main(void) {
    const char *s = "abc", *e = "", *h = "a\xE9z";
    pp(strstr(s, "abcd"), s); pp(strstr(s, "x"), s); pp(strstr(e, "a"), e); pp(strstr(s, "cb"), s);
    pp(strstr(h, "\xE9"), h);
    nl();
    return 0;
}
