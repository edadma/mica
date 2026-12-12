/* crypt: a null pointer with errno ENOSYS (POSIX.1-2024: "the functionality is not supported on
   this implementation"); yalibc has no password hashing. */
#include <unistd.h>
#include <errno.h>

char *crypt(const char *key, const char *salt)
{
    (void)key;
    (void)salt;
    errno = ENOSYS;
    return NULL;
}
