// `wcstok` keeps its place in the caller's pointer, so two strings are split at once: delimiters are
// skipped, a token's end written over, and once a string is used up every call answers a null pointer
// (C99 §7.24.4.5.7).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    wchar_t s[] = L"  a,b,,c ", x[] = L"1 2", y[] = L"p q", z[] = L",,", *st = NULL, *sx, *sy;
    pw(wcstok(NULL, L",", &st)); pw(wcstok(s, L" ,", &st)); pw(wcstok(NULL, L" ,", &st)); pw(wcstok(NULL, L" ,", &st));
    pw(wcstok(NULL, L" ,", &st)); pw(wcstok(NULL, L" ,", &st)); pu(s[3]); pu(s[8]); nl();
    pw(wcstok(x, L" ", &sx)); pw(wcstok(y, L" ", &sy)); pw(wcstok(NULL, L" ", &sx)); pw(wcstok(NULL, L" ", &sy)); pw(wcstok(NULL, L" ", &sx));
    pw(wcstok(z, L",", &st)); pw(wcstok(NULL, L",", &st)); nl();
    return 0;
}
