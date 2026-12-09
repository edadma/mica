#include "test.h"
int main(void) {
    char s[8] = "abcdef";
    memmove(s + 1, s, 5); ps(s); nl();
    memmove(s, s + 1, 5); ps(s); nl();
    return 0;
}
