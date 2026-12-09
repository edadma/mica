// `strtok_r` keeps each sequence's place in its own pointer, so two strings are taken apart turn and
// turn about; delimiters are skipped and the one ending a token written over, an empty string or one of
// delimiters alone has no token, a sequence may change its delimiters, and after the last token a null
// s answers a null pointer until a new string (POSIX.1-2024 strtok_r).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char s1[] = "a,b,,c", s2[] = ";x;y;", s3[] = "", s4[] = ",,,", s5[] = "a-b+c", *p1, *p2, *p;
    pt(strtok_r(s1, ",", &p1)); pt(strtok_r(s2, ";", &p2)); pt(strtok_r(NULL, ",", &p1)); pt(strtok_r(NULL, ";", &p2));
    pt(strtok_r(NULL, ",", &p1)); pt(strtok_r(NULL, ";", &p2)); pt(strtok_r(NULL, ",", &p1)); pt(strtok_r(NULL, ",", &p1));
    pm(s1, 6);
    pt(strtok_r(s3, ",", &p)); pt(strtok_r(NULL, ",", &p)); pt(strtok_r(s4, ",", &p)); pt(strtok_r(NULL, ",", &p));
    pt(strtok_r(s5, "-", &p)); pt(strtok_r(NULL, "+", &p)); pt(strtok_r(NULL, "+", &p)); pt(strtok_r(NULL, "+", &p)); nl();
    return 0;
}
