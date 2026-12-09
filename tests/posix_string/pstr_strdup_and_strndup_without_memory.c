// With the heap taken, `strdup` and `strndup` answer a null pointer with ENOMEM.
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    exhaust();
    errno = 0; pd(strdup("") == NULL); pd(errno == ENOMEM);
    errno = 0; pd(strndup("abc", 2) == NULL); pd(errno == ENOMEM); nl();
    return 0;
}
