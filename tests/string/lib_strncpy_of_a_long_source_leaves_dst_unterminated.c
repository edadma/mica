#include "test.h"
int main(void) {
    char b[6];
    memset(b, 'x', 6);
    strncpy(b, "abc", 3); pm(b, 6);
    strncpy(b, "defgh", 2); pm(b, 6);
    return 0;
}
