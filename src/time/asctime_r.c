/* asctime_r: asctime's text of *tm in the caller's buf, which it answers (POSIX.1-2024 asctime). buf
   is at least 26 bytes, which hold every time whose fields are in range and whose year, tm_year +
   1900, is 1000 to 9999. Outside that POSIX leaves the behaviour undefined: the text is written as
   asctime writes it, each field in full, and is as long as its fields make it, so it can pass the
   end of a 26-byte buf. */
#include "__time.h"

char *asctime_r(const struct tm *restrict tm, char *restrict buf)
{
    return __yalibc_asctime(tm, buf);
}
