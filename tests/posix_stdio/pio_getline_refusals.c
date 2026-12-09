// A null lineptr or n is EINVAL, and with the heap taken a line is ENOMEM: each answers -1 and sets the
// error indicator (POSIX.1-2024 getdelim).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char *p = NULL;
    size_t n = 0;
    errno = 0; pd((int16_t)getline(NULL, &n, stdin)); pd(errno == EINVAL); pd(ferror(stdin) != 0); clearerr(stdin);
    errno = 0; pd((int16_t)getline(&p, NULL, stdin)); pd(errno == EINVAL); pd(ferror(stdin) != 0); clearerr(stdin);
    exhaust();
    errno = 0; pd((int16_t)getline(&p, &n, stdin)); pd(errno == ENOMEM); pd(ferror(stdin) != 0); pd(p == NULL); nl();
    return 0;
}
