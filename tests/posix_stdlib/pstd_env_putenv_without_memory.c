// With the heap taken, putenv of a new variable answers nonzero with ENOMEM and the environment is as
// it was; putenv over a variable already there needs no memory and succeeds, and so does removing
// one; setenv over a variable of putenv's fails with ENOMEM and leaves putenv's string in place.
#include "test.h"
#include "posix_prelude.h"
#include <unistd.h>
#define nl() ps(".\n")
int main(void) {
    static char a[] = "A=1", a2[] = "A=2", b[] = "B=1", rm[] = "A";

    putenv(a); exhaust();
    errno = 0; pd(putenv(b) != 0); pd(errno == ENOMEM); pt(getenv("B")); pd(environ[0] == a); pd(environ[1] == NULL);
    errno = 0; pd(putenv(a2)); pd(errno); pt(getenv("A"));
    errno = 0; pd(setenv("A", "3", 1)); pd(errno == ENOMEM); pd(environ[0] == a2);
    pd(putenv(rm)); pt(getenv("A")); pd(environ[0] == NULL); nl();
    return 0;
}
