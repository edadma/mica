/* regerror: the message for errcode, a code regcomp or regexec answered (POSIX.1-2024 regerror), into
   errbuf, cut to errbuf_size - 1 bytes and a NUL; nothing is written when errbuf_size is 0. It answers
   the bytes the whole message takes with its NUL. A code of no meaning has a message too. */
#include <regex.h>
#include <string.h>

size_t regerror(int errcode, const regex_t *restrict preg, char *restrict errbuf, size_t errbuf_size)
{
    static const char messages[] =
        "Success\0No match\0Invalid regular expression\0Invalid collating element\0"
        "Invalid character class\0Trailing backslash\0Invalid back-reference\0Unmatched [\0"
        "Unmatched ( or )\0Unmatched {\0Invalid contents of {}\0Invalid range end\0Out of memory\0"
        "Repetition with nothing to repeat\0Unknown error";
    const char *m = messages;
    size_t n;
    int i;

    (void)preg;
    if (errcode < 0 || errcode > REG_BADRPT)
        errcode = REG_BADRPT + 1;
    for (i = 0; i < errcode; i++)
        m += strlen(m) + 1;
    n = strlen(m) + 1;
    if (errbuf_size) {
        size_t k = n < errbuf_size ? n - 1 : errbuf_size - 1;

        memcpy(errbuf, m, k);
        errbuf[k] = '\0';
    }
    return n;
}
