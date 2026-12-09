#include "test.h"
int main(void) {
    char b[10];
    memset(b, 'x', 10);
    b[0] = 0;
    pp(strcat(b, "ab"), b); pm(b, 6);
    pp(strcat(b, ""), b); pm(b, 6);
    strcat(b, "cd"); pm(b, 6);
    strcat(b + 2, "\xFF"); pm(b, 7);
    return 0;
}
