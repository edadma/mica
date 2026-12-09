#include "test.h"
int main(void) {
    const char *s = "abc", *e = "";
    pp(strstr(s, ""), s); pp(strstr(e, ""), e); pp(strstr(s + 3, ""), s);
    nl();
    return 0;
}
