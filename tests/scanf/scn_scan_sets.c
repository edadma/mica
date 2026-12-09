// `%[` takes the characters in its scan list, or with `^` those not in it, up to its width, and stores
// a null character after them: a `]` first is in the list, a `-` first or last is itself, `a-c` is a
// range and a range downward holds its start alone; bytes from 0x80 up compare as unsigned char. No
// character taken is a matching failure; a list with no closing `]` is one too.
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    char s[16], t[16], ch = 0;
    pd(sscanf("abcabd", "%[abc]%c", s, &ch)); ps(s); pd(ch); pd(sscanf("x y,z", "%[^,],%s", s, t)); ps(s); ps("|"); ps(t);
    pd(sscanf("]a]b", "%[]a]", s)); ps(s); pd(sscanf("ab]c", "%[^]]", s)); ps(s); nl();
    pd(sscanf("abcd", "%[a-c]", s)); ps(s); pd(sscanf("-a-b", "%[-a]", s)); ps(s); pd(sscanf("a-b", "%[a-]", s)); ps(s);
    pd(sscanf("cab", "%[c-a]", s)); ps(s); pd(sscanf("b-dx", "%[a-c-e]", s)); ps(s); nl();
    pd(sscanf("abcdef", "%2[a-z]%s", s, t)); ps(s); ps("|"); ps(t); pd(sscanf("b", "%[a]", s));
    pd(sscanf("\x80\xff\x7f", "%[\x80-\xff]", s)); pm(s, 3);
    pd(sscanf("line one\nx", "%[^\n]", s)); ps(s); pd(sscanf("aaa", "%[a", s)); pd(sscanf("abcx", "%*[abc]%s", s)); ps(s); nl();
    return 0;
}
