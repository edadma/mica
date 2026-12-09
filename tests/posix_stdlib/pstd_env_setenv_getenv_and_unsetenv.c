// A program starts with no environment; `setenv` adds a variable, keeps its value under overwrite 0 and
// replaces it under 1, copies both strings, takes an empty value and one holding '='; `getenv` finds a
// name exactly — not a prefix, not a longer one, never one holding '=' or the empty one; `unsetenv` takes
// one out and leaves the rest, and of an absent name answers 0. A null or empty name, or one holding '=',
// is EINVAL for both (POSIX.1-2024 setenv, unsetenv, getenv).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char v[4] = "abc";
    pt(getenv("HOME"));
    pd(setenv("HOME", "/root", 0)); pt(getenv("HOME")); pd(setenv("HOME", "/usr", 0)); pt(getenv("HOME"));
    pd(setenv("HOME", "/usr", 1)); pt(getenv("HOME")); nl();
    pd(setenv("PATH", "", 1)); pd(strlen(getenv("PATH"))); pt(getenv("HOM")); pt(getenv("HOMEX")); pt(getenv(""));
    pd(setenv("Q", "a=b", 1)); pt(getenv("Q")); pd(setenv("V", v, 1)); v[0] = 'z'; pt(getenv("V")); nl();
    errno = 0; pd(setenv("A=B", "x", 1)); pd(errno == EINVAL); errno = 0; pd(setenv("", "x", 1)); pd(errno == EINVAL);
    errno = 0; pd(setenv(NULL, "x", 1)); pd(errno == EINVAL); pt(getenv("A=B")); pt(getenv("A")); nl();
    pd(unsetenv("HOME")); pt(getenv("HOME")); pd(getenv("PATH") != NULL); pt(getenv("Q")); pt(getenv("V")); pd(unsetenv("HOME"));
    errno = 0; pd(unsetenv("A=B")); pd(errno == EINVAL); errno = 0; pd(unsetenv("")); pd(errno == EINVAL);
    errno = 0; pd(unsetenv(NULL)); pd(errno == EINVAL); nl();
    return 0;
}
