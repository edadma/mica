#include "test.h"
int main(void) {
    sg(strncmp("abc", "abd", 0)); sg(strncmp("abc", "abd", 2)); sg(strncmp("abc", "abd", 3));
    sg(strncmp("ab\0x", "ab\0y", 4)); sg(strncmp("ab", "abc", 2)); sg(strncmp("ab", "abc", 3));
    sg(strncmp("abc", "ab", 5)); sg(strncmp("", "", 4)); sg(strncmp("same", "same", 100));
    nl();
    return 0;
}
