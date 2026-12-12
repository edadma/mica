/* ftok: a key for the XSI interprocess communication functions, made of the file at path and the low
   8 bits of id (POSIX.1-2024): the same key for the same file and id, a different one for another id
   or, as far as 24 bits tell files apart, another file. From its high byte down the key is id's low
   8 bits, the low 8 of the file's device and the low 16 of its serial number, as stat gives them. A
   file stat has no status for answers (key_t)-1 with stat's errno. */
#include <sys/ipc.h>
#include <sys/stat.h>

key_t ftok(const char *path, int id)
{
    struct stat st;

    if (stat(path, &st) == -1)
        return (key_t)-1;
    return (key_t)((unsigned long)(id & 0xff) << 24 | (unsigned long)(st.st_dev & 0xff) << 16 |
                   (unsigned long)(st.st_ino & 0xffff));
}
