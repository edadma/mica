#include "test.h"
int main(void) {
    const char *s = "abcabcab";
    pp(strstr(s, "abc"), s); pp(strstr(s, "cab"), s); pp(strstr(s, "b"), s);
    pp(strstr(s, "ab"), s); pp(strstr(s, "abcabcab"), s); pp(strstr(s, "cabcab"), s);
    nl();
    return 0;
}
