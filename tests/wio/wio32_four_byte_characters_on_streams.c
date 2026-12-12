// Where wchar_t is wider than 16 bits a character past U+FFFF is four bytes on a stream: `fgetwc` reads
// F0 9F 98 80 as U+1F600 and `ungetwc` gives it back whole; an overlong form and the end of the file
// inside a character are encoding errors; `fputwc`, `fputws` and `fwprintf` write such characters into
// an `open_wmemstream`, whose memory holds each as one wide character, and `fputwc` refuses a surrogate
// and a value past U+10FFFF with EILSEQ and the error indicator. `%lc` and `%ls` of the printf family
// write the four bytes, a precision never cutting one; `%s` of the wprintf family reads them; `%lc` and
// `%ls` of the scanf family read them, the width counting characters, and `%s` of the wscanf family writes them. Each line names what
// it checks and says ok. A target whose wchar_t is of 16 bits has no such characters and says so
// instead.
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#if WCHAR_MAX > 0xFFFF
static void chk(const char *what, int ok) { printf("%s: %s\n", what, ok ? "ok" : "WRONG"); }

int main(void)
{
    static char in[] = "a\xf0\x9f\x98\x80\xf4\x8f\xbf\xbf\xf0\x90\x80\x80z";
    static char over[] = "\xf0\x8f\xbf\xbf";
    static char cut[] = "\xf0\x9f\x98";
    static const wchar_t wide[] = {0x1F600, 0x41, 0x10FFFF, 0};
    wchar_t *mem = NULL, w[8], line[8];
    size_t size = 0;
    char b[32];
    FILE *f;

    f = fmemopen(in, sizeof in - 1, "r");
    chk("fgetwc reads four bytes", f && fgetwc(f) == 0x61 && fgetwc(f) == 0x1F600);
    chk("ungetwc keeps the whole character", ungetwc(0x1F600, f) == 0x1F600 && fgetwc(f) == 0x1F600 && fgetwc(f) == 0x10FFFF);
    chk("fgetws", fgetws(line, 8, f) == line && line[0] == 0x10000 && line[1] == 0x7A && line[2] == 0);
    chk("then the end", fgetwc(f) == WEOF && feof(f) && !ferror(f));
    fclose(f);
    f = fmemopen(over, sizeof over - 1, "r");
    errno = 0;
    chk("fgetwc refuses an overlong", f && fgetwc(f) == WEOF && ferror(f) && errno == EILSEQ);
    fclose(f);
    f = fmemopen(cut, sizeof cut - 1, "r");
    errno = 0;
    chk("fgetwc refuses a cut character", f && fgetwc(f) == WEOF && ferror(f) && errno == EILSEQ);
    fclose(f);

    f = open_wmemstream(&mem, &size);
    chk("fputwc writes U+1F600", f && fputwc(0x1F600, f) == 0x1F600 && fputwc(0x10000, f) == 0x10000);
    chk("fputws and fwprintf", fputws(wide, f) >= 0 && fwprintf(f, L"%lc%ls", (wint_t)0x10FFFF, wide) == 4);
    fflush(f);
    chk("the memory holds wide characters", size == 9 && mem[0] == 0x1F600 && mem[1] == 0x10000 && !wmemcmp(mem + 2, wide, 3) &&
        mem[5] == 0x10FFFF && !wmemcmp(mem + 6, wide, 4));
    errno = 0;
    chk("fputwc refuses a surrogate", fputwc(0xD800, f) == WEOF && errno == EILSEQ && ferror(f));
    clearerr(f);
    errno = 0;
    chk("fputwc refuses past U+10FFFF", fputwc(0x110000, f) == WEOF && errno == EILSEQ && ferror(f));
    fclose(f);
    chk("nothing more was written", size == 9 && mem[9] == 0);
    free(mem);

    memset(b, 0x55, sizeof b);
    chk("%lc writes four bytes", snprintf(b, sizeof b, "%lc|", (wint_t)0x1F600) == 5 && !strcmp(b, "\xf0\x9f\x98\x80|"));
    chk("%ls writes them", snprintf(b, sizeof b, "%ls", wide) == 9 && !strcmp(b, "\xf0\x9f\x98\x80" "A\xf4\x8f\xbf\xbf"));
    chk("a precision does not cut one", snprintf(b, sizeof b, "%.8ls|", wide) == 6 && !strcmp(b, "\xf0\x9f\x98\x80" "A|"));
    chk("a width counts bytes", snprintf(b, sizeof b, "%6lc|", (wint_t)0x10000) == 7 && !strcmp(b, "  \xf0\x90\x80\x80|"));
    errno = 0;
    chk("%lc refuses past U+10FFFF", snprintf(b, sizeof b, "%lc", (wint_t)0x110000) < 0 && errno == EILSEQ);
    chk("%s of swprintf reads them", swprintf(w, 8, L"%s|", "\xf0\x9f\x98\x80" "A\xf4\x8f\xbf\xbf") == 4 && !wmemcmp(w, wide, 3) && w[3] == L'|' && w[4] == 0);
    errno = 0;
    chk("%s of swprintf refuses an overlong", swprintf(w, 8, L"%s", over) < 0 && errno == EILSEQ);

    w[0] = w[1] = 0x55;
    chk("%lc of sscanf", sscanf("\xf0\x9f\x98\x80z", "%lc", w) == 1 && w[0] == 0x1F600 && w[1] == 0x55);
    errno = 0;
    chk("%lc of sscanf cut by the end of input", sscanf("\xf0\x9f\x98\x80\xf0\x9f\x98", "%2lc", w) != 1 && errno == EILSEQ);
    chk("%ls of sscanf", sscanf("\xf0\x9f\x98\x80" "A\xf4\x8f\xbf\xbf z", "%ls", w) == 1 && !wmemcmp(w, wide, 4));
    errno = 0;
    chk("%ls of sscanf refuses past U+10FFFF", sscanf("\xf4\x90\x80\x80", "%ls", w) != 1 && errno == EILSEQ);
    memset(b, 0x55, sizeof b);
    chk("%s of swscanf", swscanf(wide, L"%s", b) == 1 && !strcmp(b, "\xf0\x9f\x98\x80" "A\xf4\x8f\xbf\xbf"));
    chk("%ls of swscanf", swscanf(wide, L"%ls", w) == 1 && !wmemcmp(w, wide, 4));
    return 0;
}
#else
int main(void)
{
    puts("16-bit wchar_t: not applicable");
    return 0;
}
#endif
