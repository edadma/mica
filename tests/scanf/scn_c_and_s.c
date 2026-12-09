// `%c` takes exactly its width of characters, one by default, white space included, and stores no
// null character; fewer than the width is a matching failure, none an input failure. `%s` skips white
// space and takes characters up to the next, every kind of it, storing a null character after them.
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    char ch = 0, s[8], t[8], u[8], v[8], w[8], x[8];
    pd(sscanf(" x", "%c", &ch)); pd(ch); pd(sscanf(" x", " %c", &ch)); pd(ch);
    memset(s, '#', 8); pd(sscanf("abcdef", "%3c", s)); show(s, 4); pd(sscanf("ab", "%3c", s)); pd(sscanf("\n\t", "%2c", s)); pm(s, 2);
    memset(s, '#', 8); pd(sscanf("  hello world", "%s%s", s, t)); ps(s); ps(" "); ps(t); nl();
    pd(sscanf("a\tb\nc\vd\fe\rf", "%s%s%s%s%s%s", s, t, u, v, w, x)); ps(s); ps(t); ps(u); ps(v); ps(w); ps(x);
    memset(s, '#', 8); pd(sscanf("abcdef", "%3s", s)); show(s, 5); nl();
    return 0;
}
