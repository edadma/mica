#include "test.h"
int main(void) {
    sg(strcmp("", "")); sg(strcmp("", "a")); sg(strcmp("a", ""));
    sg(strcmp("abc", "abc")); sg(strcmp("abc", "abd")); sg(strcmp("abd", "abc"));
    sg(strcmp("ab", "abc")); sg(strcmp("abc", "ab"));
    sg(strcmp("\x80", "a")); sg(strcmp("a", "\x80")); sg(strcmp("\xFF", "\xFE"));
    nl();
    return 0;
}
