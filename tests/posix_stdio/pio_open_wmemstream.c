// The stream is wide-oriented from the open and refuses a byte write; the buffer and size are
// published from the open — an empty wide string — and after each flush, the size counting wide
// characters whatever bytes each takes as a multibyte character, the smaller of the position and the
// length; a move counts wide characters, back to overwrite one, and past the end where a write fills
// the gap with null wide characters; the contents always end in a null wide character; fclose
// publishes them a last time and the buffer is the caller's to free; the stream does not read; a null
// bufp or sizep is EINVAL (POSIX.1-2024 open_wmemstream).
#include "test.h"
#include "posix_prelude.h"
#include <wchar.h>
static void pw(const wchar_t *s, size_t n) { size_t i; for (i = 0; i < n; i++) pu((uint16_t)s[i]); }
static void end(void) { ps("|"); nl(); }
int main(void) {
    wchar_t *p = (wchar_t *)1;
    size_t z = 99;
    FILE *f = open_wmemstream(&p, &z);
    pd(z); pd(p[0] == 0); pd(fwide(f, 0) > 0); pd(fwide(f, -1) > 0); end();
    fputwc(L'h', f); fputwc((wchar_t)0xE9, f); fputwc((wchar_t)0x20AC, f); fflush(f); pd(z); pw(p, z + 1); end();
    pd(fwprintf(f, L" %d%ls", 42, L"ab")); fflush(f); pd(z); pw(p, z + 1); end();
    pd(fseek(f, 1, SEEK_SET)); fflush(f); pd(z); pd(ftell(f)); fputwc(L'X', f); fflush(f); pd(z); pw(p, 9); end();
    fseek(f, 0, SEEK_END); fflush(f); pd(z); pd(fseek(f, 10, SEEK_SET)); fflush(f); pd(z); fputwc(L'Y', f); fflush(f); pd(z); pd(ftell(f)); end();
    errno = 0; pd(fgetwc(f) == WEOF); pd(errno == EBADF); clearerr(f);
    errno = 0; pd(fputc('q', f)); pd(errno == EBADF); clearerr(f);
    errno = 0; pd(fseek(f, -1, SEEK_SET)); pd(errno == EINVAL); end();
    pd(fclose(f)); pd(z); pw(p, 12); end(); free(p);
    errno = 0; pd(open_wmemstream(NULL, &z) == NULL); pd(errno == EINVAL);
    errno = 0; pd(open_wmemstream(&p, NULL) == NULL); pd(errno == EINVAL); end();
    return 0;
}
