// putenv, environ and secure_getenv (POSIX.1-2024 putenv, XBD 8.1): a program starts with environ at
// an empty array; putenv's string is itself the entry, so writing to it changes what getenv answers;
// putenv replaces a variable in place, setenv's among them, and setenv and unsetenv leave putenv's
// strings as they were; a string with no '=' removes its variable and an empty one is EINVAL; the
// same string may be put twice, one of setenv's own too. A program may point environ at its own
// array, which setenv copies before it grows and unsetenv closes up in place, or at nothing; and
// unsetenv removes every entry of a name. secure_getenv is getenv.
#include "test.h"
#include "posix_prelude.h"
#include <unistd.h>
#define nl() ps(".\n")
static void env(void) { char **e; for (e = environ; *e; e++) { putchar('['); ps(*e); ps("] "); } nl(); }
int main(void) {
    static char a[] = "A=1", b[] = "B=2", a2[] = "A=3", rm[] = "B", nope[] = "NOPE", empty[] = "";
    static char *mine[] = {"X=x", "Y=y", NULL}, *twice[] = {"D=1", "D=2", NULL};

    pd(environ != NULL); pd(environ[0] == NULL); pt(getenv("A")); pt(secure_getenv("A")); nl();
    pd(putenv(a)); pd(getenv("A") == a + 2); pd(environ[0] == a); a[2] = '7'; pt(getenv("A"));
    pt(secure_getenv("A")); env();
    pd(putenv(b)); pd(setenv("C", "3", 1)); pd(putenv(a2)); pd(environ[0] == a2); env();
    pd(setenv("A", "s", 1)); pd(environ[0] != a2); pt(a2); env();
    pd(putenv(a)); pd(environ[0] == a); env();
    pd(setenv("B", "z", 0)); pd(environ[1] == b); pd(putenv(rm)); pd(putenv(nope)); env();
    pd(unsetenv("A")); pt(a); env();
    errno = 0; pd(putenv(empty) != 0); pd(errno == EINVAL); nl();
    environ = mine; pt(getenv("Y")); pd(setenv("Z", "z", 1)); pd(environ != mine); pd(mine[2] == NULL); env();
    pd(unsetenv("X")); pd(putenv(b)); pt(mine[0]); env();
    environ = mine; pd(unsetenv("X")); pd(mine[1] == NULL); env();
    environ = NULL; pt(getenv("Y")); pd(unsetenv("Y")); pd(setenv("Q", "q", 1)); env();
    pd(putenv(b)); pd(putenv(b)); env();
    pd(putenv(getenv("Q") - 2)); pt(getenv("Q")); pd(setenv("Q", "r", 1)); env();
    environ = twice; pt(getenv("D")); pd(unsetenv("D")); pd(twice[0] == NULL); nl();
    return 0;
}
