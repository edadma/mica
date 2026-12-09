// `strtok` skips leading delimiters, ends each token by writing a null character over the delimiter
// after it, continues from there on a null first argument with whatever delimiters that call gives,
// and gives NULL at the end and on every call after it; an all-delimiter or empty string has no token,
// and an empty set makes the rest one token (C99 §7.21.5.8).
#include "test.h"
static void show(const char *s, int n) { int i; for (i = 0; i < n; i++) putchar(s[i] ? s[i] : '.'); putchar(' '); }

int main(void) {
    char s[] = "_a_bc__d_";
    char t[] = "ab_cd";
    char u[] = "a,b;;c d";
    char v[] = "///";
    char w[] = "";
    char x[] = "abc";
    pp(strtok(s, "_"), s); pp(strtok(NULL, "_"), s); pp(strtok(NULL, "_"), s); pp(strtok(NULL, "_"), s);
    pp(strtok(NULL, "_"), s); show(s, 10); nl();
    pp(strtok(t, "_"), t); pp(strtok(NULL, "_"), t); pp(strtok(NULL, "_"), t); show(t, 6); nl();
    pp(strtok(u, ","), u); pp(strtok(NULL, ";"), u); pp(strtok(NULL, "; "), u); pp(strtok(NULL, ""), u);
    pp(strtok(NULL, ""), u); show(u, 9); nl();
    pp(strtok(v, "/"), v); pp(strtok(NULL, "/"), v); pp(strtok(w, "x"), w); pp(strtok(x, ""), x);
    pp(strtok(NULL, "b"), x); show(x, 4); nl();
    return 0;
}
