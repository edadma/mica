// wordexp makes a string's words as a shell does, with no shell: blanks separate words; quotes and a
// backslash keep characters as themselves, an empty quoted word being a word; $name and ${name} take
// the environment's values, an unquoted value split at IFS (white space by default, ":" and " :"
// tried, never where it is empty) and an empty one no word; ~ and ~/ take HOME, ~name stays; the
// - + = ? forms and their colon forms choose between the value and a word, = setting the variable;
// ${#name} counts; # ## % %% cut the shortest or longest prefix or suffix a pattern matches; $? and
// $# are 0, other special parameters unset, a lone $ itself. A word with an unquoted pattern
// character becomes the names glob finds (dir_prelude.h's tree: a.c, b.c, "x y"), or stays where
// none match; a quoted one never, nor a backslash from a value. An unquoted | ; ( ) { } newline < >
// & is WRDE_BADCHAR, 2; a command substitution, of either spelling, quoted or not, with or without
// WRDE_NOCMD, and an arithmetic expansion are WRDE_CMDSUB, 4; an open quote or brace and a form that
// is none are WRDE_SYNTAX, 5; an unset name under WRDE_UNDEF, and the ? form of an unset one, are
// WRDE_BADVAL, 3. A word passed over sets nothing. A failure leaves the caller's words as they were.
// WRDE_DOOFFS keeps we_offs null pointers first, WRDE_APPEND adds words, WRDE_REUSE frees the old
// first; wordfree twice is safe. With the heap full it is WRDE_NOSPACE, 1, with no words. Each line:
// the answer, the count, each word in brackets.
#include <stdlib.h>
#include <wordexp.h>
#include "test.h"
static const char *const fs[] = { "a.c", "b.c", "x y", 0 };
#include "dir_prelude.h"
static void words(const wordexp_t *we, size_t from) {
    size_t i;

    for (i = 0; i < we->we_wordc; i++) { putchar('['); ps(we->we_wordv[from + i]); ps("] "); }
}
static void x(const char *s, int flags) {
    wordexp_t we;
    int r = wordexp(s, &we, flags);

    pd(r);
    if (!r) { pu((uint16_t)we.we_wordc); words(&we, 0); wordfree(&we); }
    eol();
}
static void e(const char *s, int flags) {
    wordexp_t we;
    int r = wordexp(s, &we, flags);

    pd(r);
    if (!r) wordfree(&we);
}
int main(void) {
    wordexp_t we;
    char **was;
    int r;

    setenv("HOME", "/home/u", 1); setenv("V", "val", 1); setenv("E", "", 1); setenv("S", "a b  c", 1);
    setenv("P", "*.c", 1); setenv("F", "dir/sub/file.tar.gz", 1); setenv("B", "x\\*", 1);
    setenv("C", "a:b::c:", 1); setenv("D", "a : b", 1);
    x("one two  three", 0); x("", 0); x("   ", 0);
    x("'a b' \"c d\" e\\ f", 0); x("'' \"\"", 0); x("\"a\\\"b\\$V\\\\c\\d\" a\\\nb", 0);
    x("$V ${V} x${V}y $Vz", 0); x("$S \"$S\" p${S}q", 0); x("$E \"$E\" x", 0);
    x("~ ~/f ~u a~ \"~\"", 0);
    x("${U-def} ${U:-def} ${E-def} ${E:-def} ${V-def}", 0); x("${V+alt} ${U+alt} ${E+alt} ${E:+alt}", 0);
    x("${N=new} $N ${N=other} ${U:-a b} \"${U:-a b}\"", 0);
    x("${#V} ${#U} ${#}", 0);
    x("${F#*/} ${F##*/} ${F%.*} ${F%%.*} ${F%x} ${F#\"*\"/}", 0);
    x("$? $# $$x $ a$", 0);
    x("*.c '*.c' \"*.c\" \\*.c $P \"$P\" z* x\\ *", 0); x("$B", 0);
    setenv("IFS", ":", 1); x("$C", 0);
    setenv("IFS", " :", 1); x("$D $S", 0);
    setenv("IFS", "", 1); x("$S", 0);
    unsetenv("IFS");

    e("a|b", 0); e("a;b", 0); e("(a)", 0); e("a{b", 0); e("a}", 0); e("a\nb", 0); e("a<b", 0); e("a&", 0); e("a>b", 0); eol();
    x("'a|b' \"a;b\" a\\&", 0);
    e("$(ls)", 0); e("`ls`", 0); e("$(ls)", WRDE_NOCMD); e("\"$(ls)\"", 0); e("$((1+2))", 0); eol();
    x("'$(ls)' \\`", 0);
    e("'abc", 0); e("\"abc", 0); e("${V", 0); e("${V!x}", 0); e("${}", 0); e("${V:%x}", 0); e("${#V-x}", 0); e("${1=x}", 0);
    e("${V-abc", 0); eol();
    e("$U", WRDE_UNDEF); e("${U}", WRDE_UNDEF); e("${#U}", WRDE_UNDEF); e("${U%x}", WRDE_UNDEF); e("${U-x}", WRDE_UNDEF);
    e("$V", WRDE_UNDEF); e("${U?msg}", 0); e("${U:?}", 0); e("${E:?m}", 0); e("${E?m}", 0); eol();
    x("${V+${N2=set}} ${U+${N3=set}}y", 0);
    pu(getenv("N3") == 0); ps(getenv("N2")); putchar(' '); ps(getenv("N")); putchar(' '); eol();

    wordexp("a b", &we, 0); was = we.we_wordv;
    r = wordexp("a|b", &we, 0); pd(r); pu((uint16_t)we.we_wordc); pu(we.we_wordv == was); eol();
    wordfree(&we);
    we.we_offs = 1;
    wordexp("a b", &we, WRDE_DOOFFS); wordexp("c", &we, WRDE_DOOFFS | WRDE_APPEND);
    pu((uint16_t)we.we_wordc); pu(we.we_wordv[0] == 0); words(&we, 1); pu(we.we_wordv[4] == 0); eol();
    wordexp("d e", &we, WRDE_REUSE);
    pu((uint16_t)we.we_wordc); words(&we, 0); pu(we.we_wordv[2] == 0); eol();
    wordfree(&we); wordfree(&we); pu(we.we_wordv == 0); pu((uint16_t)we.we_wordc); eol();

    while (malloc(8)) ;
    r = wordexp("a", &we, 0); pd(r); pu((uint16_t)we.we_wordc); pu(we.we_wordv == 0); eol();
    pd(fs_open); eol();
    return 0;
}
