// `%l[` of a narrow format with members of four bytes: where wchar_t is wider than 16 bits U+1F600
// (F0 9F 98 80) matches itself whole and not U+1F601, which shares its first three bytes; a range
// compares code points, from three bytes to four as well; after ^ the character the list stops at is
// left whole, on a string and on a stream; the width counts characters; the end of the input inside a
// character is an input failure with EILSEQ. Where wchar_t is of 16 bits it holds no such character:
// a list naming one is a matching failure, and input holding one an input failure with EILSEQ. Each
// line prints the count assigned, %n's count (-1 when not stored) and the wide characters in hex.
#include <errno.h>
#include <stdio.h>
#include <wchar.h>

static wchar_t w[8];
static int n;

static void fill(void) { int i; for (i = 0; i < 8; i++) w[i] = 7; n = -1; }
static void show(const char *what, int r, int k)
{
    int i;

    printf("%s: %d %d", what, r, n);
    for (i = 0; i < k; i++)
        printf(" %lx", (unsigned long)w[i]);
    printf("\n");
}

int main(void)
{
    static char in[] = "a\xf0\x9f\x98\x80z";
    FILE *f;
    int r;

    fill(); show("one member", sscanf("\xf0\x9f\x98\x80\xf0\x9f\x98\x80\xf0\x9f\x98\x81", "%l[\xf0\x9f\x98\x80]%n", w, &n), 4);
    fill(); show("not its neighbour", sscanf("\xf0\x9f\x98\x81", "%l[\xf0\x9f\x98\x80]%n", w, &n), 1);
    fill(); show("a range", sscanf("\xf0\x9f\x98\x81\xf0\x9f\x98\x90\xf0\x9f\x98\x91", "%l[\xf0\x9f\x98\x80-\xf0\x9f\x98\x90]%n", w, &n), 3);
    fill(); show("three bytes to four", sscanf("\xe2\x82\xac\xf0\x9f\x98\x80\xf0\x9f\x98\x81", "%l[\xe2\x82\xac-\xf0\x9f\x98\x80]%n", w, &n), 3);
    fill(); show("after ^", sscanf("a\xf0\x9f\x98\x81\xf0\x9f\x98\x80", "%l[^\xf0\x9f\x98\x80]%n%lc", w, &n, w + 4), 5);
    fill(); show("a width", sscanf("\xf0\x9f\x98\x80\xf0\x9f\x98\x81", "%1l[\xf0\x9f\x98\x80\xf0\x9f\x98\x81]%n", w, &n), 2);
    fill(); errno = 0; r = sscanf("\xf0\x9f\x98\x80\xf0\x9f\x98", "%l[^x]%n", w, &n);
    show("cut by the end", r, 0); printf("EILSEQ: %d\n", errno == EILSEQ);
    fill(); errno = 0; r = sscanf("\xf0\x9f\x98\x80", "%l[^x]%n", w, &n);
    show("input of four bytes", r, 1); printf("EILSEQ: %d\n", errno == EILSEQ);
    f = fmemopen(in, sizeof in - 1, "r");
    fill(); show("a stream", fscanf(f, "%l[a]%n", w, &n), 2);
    fill(); show("then", fscanf(f, "%lc%n", w, &n), 1);
    printf("and then: %d\n", fgetc(f));
    fclose(f);
    return 0;
}
