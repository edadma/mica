// cpio.h compiles alone and gives the c_mode values and magic POSIX.1-2024's cpio format fixes. Line
// 1: the permission bits in octal; line 2: the file types; line 3: MAGIC.
#include <cpio.h>
#include <stdio.h>
int main(void) {
    printf("%o %o %o %o %o %o %o %o %o %o %o %o\n", C_IRUSR, C_IWUSR, C_IXUSR, C_IRGRP, C_IWGRP, C_IXGRP,
           C_IROTH, C_IWOTH, C_IXOTH, C_ISUID, C_ISGID, C_ISVTX);
    printf("%lo %o %lo %o %o %lo %lo %lo\n", (unsigned long)C_ISDIR, C_ISFIFO, (unsigned long)C_ISREG, C_ISBLK,
           C_ISCHR, (unsigned long)C_ISCTG, (unsigned long)C_ISLNK, (unsigned long)C_ISSOCK);
    printf("%s %u\n", MAGIC, (unsigned)sizeof MAGIC);
    return 0;
}
