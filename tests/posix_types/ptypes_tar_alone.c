// tar.h compiles alone and gives the ustar header values POSIX.1-2024 fixes. Line 1: TMAGIC, TMAGLEN
// (the magic with its null), TVERSION, TVERSLEN (without one); line 2: the typeflag characters, AREGTYPE
// as its code; line 3: the mode bits in octal.
#include <tar.h>
#include <stdio.h>
int main(void) {
    printf("%s %d %u %s %d\n", TMAGIC, TMAGLEN, (unsigned)sizeof TMAGIC, TVERSION, TVERSLEN);
    printf("%c %d %c %c %c %c %c %c %c\n", REGTYPE, AREGTYPE, LNKTYPE, SYMTYPE, CHRTYPE, BLKTYPE, DIRTYPE,
           FIFOTYPE, CONTTYPE);
    printf("%o %o %o %o %o %o %o %o %o %o %o %o\n", TSUID, TSGID, TSVTX, TUREAD, TUWRITE, TUEXEC, TGREAD,
           TGWRITE, TGEXEC, TOREAD, TOWRITE, TOEXEC);
    return 0;
}
