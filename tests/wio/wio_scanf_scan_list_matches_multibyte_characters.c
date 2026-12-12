// With the l modifier the scan list of a narrow format holds multibyte characters and `%l[` reads the
// input a character at a time, as mbrtowc does (C99 §7.19.6.2p12): a member of two or three bytes
// matches that whole character and no other sharing its first byte; a range compares code points,
// and one whose end is below its start holds the start alone; after ^ the character the list stops at
// is left whole for the next conversion, on a string and on a stream; the width counts characters.
// A list that is not whole multibyte characters is a matching failure; input that the end cuts inside
// a character is an input failure with EILSEQ. A wide format's `%[` matches wide characters as they
// are, with l and without.
#include <stdio.h>
#include "test.h"
#include "wchar_prelude.h"
static void fill(wchar_t *w) { int i; for (i = 0; i < 8; i++) w[i] = 7; }
int main(void) {
    static char in[] = "ab\xe2\x82\xac" "c\xc3\xa9" "d";
    wchar_t w[8];
    char b[8], buf[32];
    int n = 0, c = 0;
    FILE *f;
    /* Two bytes: é takes é and not è, which shares its first byte. */
    fill(w); pd(sscanf("\xc3\xa9\xc3\xa9\xc3\xa8z", "%l[\xc3\xa9]%n", w, &n)); pd(n); pwn(w, 4);
    fill(w); pd(sscanf("\xc3\xa8", "%l[\xc3\xa9]", w)); pu(w[0]);
    fill(w); pd(sscanf("\xc3\xa8\xc3\xa9z", "%l[\xc3\xa9\xc3\xa8]%n", w, &n)); pd(n); pwn(w, 3); ps("."); nl();
    /* Three bytes, and members of one, two and three bytes together. */
    fill(w); pd(sscanf("\xe2\x82\xac\xe2\x82\xac" "a", "%l[\xe2\x82\xac]%n", w, &n)); pd(n); pwn(w, 4);
    fill(w); pd(sscanf("\xe2\x82\xad", "%l[\xe2\x82\xac]", w)); pu(w[0]);
    fill(w); pd(sscanf("a\xe2\x82\xac\xc3\xa9" "b", "%l[a\xe2\x82\xac\xc3\xa9]%n%c", w, &n, &c)); pd(n); pu(c); pwn(w, 4); ps("."); nl();
    /* After ^ the character the list stops at is left whole. */
    fill(w); pd(sscanf("ab\xc3\xa8\xc3\xa9" "c", "%l[^\xc3\xa9]%n%lc", w, &n, w + 5)); pd(n); pwn(w, 6);
    fill(w); pd(sscanf("\xc3\xa9\xe2\x82\xac", "%l[^\xc3\xa8]%n", w, &n)); pd(n); pwn(w, 3);
    fill(w); pd(sscanf("\xc3\xa9", "%l[^\xc3\xa9]", w)); pu(w[0]); ps("."); nl();
    /* Ranges compare code points: à-ÿ, z-é across one and two bytes, a three-byte range, an end below
       the start, and after ^. */
    fill(w); pd(sscanf("\xc3\xa0\xc3\xa9\xc3\xbf\xc4\x80", "%l[\xc3\xa0-\xc3\xbf]%n", w, &n)); pd(n); pwn(w, 4);
    fill(w); pd(sscanf("z{\xc3\xa8\xc3\xaa", "%l[z-\xc3\xa9]%n", w, &n)); pd(n); pwn(w, 4);
    fill(w); pd(sscanf("\xe2\x82\xac\xe2\x82\xa0\xe2\x83\x80", "%l[\xe2\x82\xa0-\xe2\x82\xbf]%n", w, &n)); pd(n); pwn(w, 3);
    fill(w); pd(sscanf("\xc3\xa9\xc3\xa8" "a", "%l[\xc3\xa9-a]%n", w, &n)); pd(n); pwn(w, 2);
    fill(w); pd(sscanf("ab\xc3\xa9", "%l[^\xc3\xa0-\xc3\xbf]%n", w, &n)); pd(n); pwn(w, 3); ps("."); nl();
    /* The width counts characters. */
    fill(w); pd(sscanf("\xc3\xa9\xe2\x82\xac\xc3\xa8z", "%2l[\xc3\xa9\xc3\xa8\xe2\x82\xac]%n%lc", w, &n, w + 5)); pd(n); pwn(w, 6);
    fill(w); pd(sscanf("\xe2\x82\xac" "ab", "%1l[^z]%n", w, &n)); pd(n); pwn(w, 2); ps("."); nl();
    /* The end of the input inside a character, an ill-formed character, and a list that is not whole
       characters. */
    errno = 0; pd(sscanf("\xc3\xa9\xc3", "%l[\xc3\xa9]", w)); pd(errno == EILSEQ);
    errno = 0; pd(sscanf("\xe2\x82", "%l[^x]", w)); pd(errno == EILSEQ);
    errno = 0; pd(sscanf("\xc3(", "%l[\xc3\xa9(]", w)); pd(errno == EILSEQ);
    pd(sscanf("a", "%l[a\xc3]", w)); pd(sscanf("a", "%l[a\xc3\xa9\xa9]", w)); ps("."); nl();
    /* On a stream the character the list stops at is read again by the next conversion: from a
       buffer that holds it, from an unbuffered stream, and from a buffer of four bytes refilled
       inside €, where the stream's file moves back. */
    f = fmemopen(in, sizeof in - 1, "r");
    setvbuf(f, buf, _IOFBF, sizeof buf);
    fill(w); pd(fscanf(f, "%l[ab]%n", w, &n)); pd(n); pwn(w, 3);
    pd(fscanf(f, "%lc", w)); pu(w[0]);
    fill(w); pd(fscanf(f, "%l[^\xc3\xa9]", w)); pwn(w, 2); pd(fscanf(f, "%lc", w)); pu(w[0]); pd(fgetc(f)); pd(fgetc(f));
    fclose(f);
    f = fmemopen(in, sizeof in - 1, "r");
    setvbuf(f, NULL, _IONBF, 0);
    fill(w); pd(fscanf(f, "%l[^\xc3\xa9]", w)); pwn(w, 5); pd(fscanf(f, "%lc", w)); pu(w[0]); pd(fgetc(f));
    fclose(f);
    f = fmemopen(in, sizeof in - 1, "r");
    setvbuf(f, buf, _IOFBF, 4);
    fill(w); pd(fscanf(f, "%l[ab]%n", w, &n)); pd(n); pwn(w, 3); pd((int)ftell(f));
    pd(fscanf(f, "%lc", w)); pu(w[0]); pd(fgetc(f));
    fclose(f); ps("."); nl();
    /* A wide format's list holds wide characters. */
    fill(w); pd(swscanf(L"\xe9\xe9\xe8", L"%l[\xe9]%n", w, &n)); pd(n); pwn(w, 3);
    fill(w); pd(swscanf(L"\x20ac" L"a\x20ad", L"%l[^\x20ad]%n", w, &n)); pd(n); pwn(w, 3);
    b[3] = 7; pd(swscanf(L"\xe8\xff\x100", L"%[\xe0-\xff]%n", b, &n)); pd(n); pb(b, 5); ps("."); nl();
    return 0;
}
