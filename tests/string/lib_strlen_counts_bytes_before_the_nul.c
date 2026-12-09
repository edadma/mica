#include "test.h"
int main(void) {
    static char big[301];
    memset(big, 'z', 300);
    pu((uint16_t)strlen("")); pu((uint16_t)strlen("a")); pu((uint16_t)strlen("hello"));
    pu((uint16_t)strlen("\xFF\x80")); pu((uint16_t)strlen("ab\0cd")); pu((uint16_t)strlen(big));
    nl();
    return 0;
}
