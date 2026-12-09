// `strcasecmp` and `strncasecmp` compare as strcmp after tolower in the POSIX locale: the 26 letters
// match either case and nothing else maps — '[' is below 'a' once 'A' is lowered, a byte from 128 up is
// itself — and `strncasecmp` looks at most n bytes, none for n 0, stopping at a NUL within them
// (POSIX.1-2024 strcasecmp).
#include "test.h"
#include "posix_prelude.h"
#include <strings.h>
int main(void) {
    sg(strcasecmp("Hello", "hELLO")); sg(strcasecmp("abc", "ABD")); sg(strcasecmp("abd", "ABC")); sg(strcasecmp("ab", "AB C"));
    sg(strcasecmp("", "")); sg(strcasecmp("a", "")); sg(strcasecmp("[", "A")); sg(strcasecmp("\xE9", "\xC9"));
    sg(strcasecmp("@", "`")); sg(strcasecmp("Z", "z")); nl();
    sg(strncasecmp("abcX", "ABCy", 3)); sg(strncasecmp("abcX", "ABCy", 4)); sg(strncasecmp("abc", "ABD", 0));
    sg(strncasecmp("ab", "AB", 5)); sg(strncasecmp("a", "B", 1)); sg(strncasecmp("abz", "ABQ", 3)); sg(strncasecmp("abz", "ABQ", 2)); nl();
    return 0;
}
