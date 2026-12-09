#include "test.h"
int main(void) {
    const char *s = "aaab", *t = "abababc";
    pp(strstr(s, "aab"), s); pp(strstr(t, "ababc"), t); pp(strstr(s, "aaaab"), s);
    nl();
    return 0;
}
