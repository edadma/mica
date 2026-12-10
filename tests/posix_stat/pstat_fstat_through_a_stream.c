// fstat of a stream's fd sees the file, not the stream's buffer: what fputs has written is not in
// st_size until fflush (or fclose) writes it, and what fgetc has read ahead is past the fd's offset.
// fstat moves neither the fd's offset nor the stream's position. Each line: fstat's answer, errno, the
// fd's offset after it, the status; then fgetc's byte and ftell's position.
#include <errno.h>
#include <unistd.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "stat_prelude.h"
static void st(int fd) { struct stat s; fill(&s); errno = 7; pd(fstat(fd, &s)); pd(errno); pll(lseek(fd, 0, SEEK_CUR)); pst(&s); eol(); }
int main(void) {
    FILE *f = fopen("s", "w");
    fputs("abc", f); st(fileno(f));
    fflush(f); st(fileno(f));
    fputs("de", f); st(fileno(f));
    fclose(f);
    f = fopen("s", "r");
    pd(fgetc(f)); st(fileno(f));
    pll(ftell(f)); eol();
    fclose(f);
    return 0;
}
