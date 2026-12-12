/* fmtmsg: writes a message of up to five components (POSIX.1-2024 fmtmsg) as

       label: SEVERITY: text
       TO FIX: action tag

   to the standard error stream (descriptor 2) where the classification has MM_PRINT. A null
   component is left out with its separator, and so is the severity MM_NOSEV or one that is none of
   MM_HALT, MM_ERROR, MM_WARNING and MM_INFO; a line with nothing on it is not written. The
   environment's MSGVERB — the keywords label, severity, text, action and tag, between colons —
   chooses the components written; unset, empty or holding anything else, it chooses them all. There
   is no console, so MM_CONSOLE always fails. Answers MM_OK; MM_NOMSG where the message could not be
   written to the standard error stream; MM_NOCON where it was asked for the console alone or the
   standard error stream took it; MM_NOTOK where both were asked for and both failed. */
#include <fmtmsg.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const char *const keywords[] = {"label", "severity", "text", "action", "tag"};
static const char *const severities[] = {"HALT", "ERROR", "WARNING", "INFO"};

/* The components MSGVERB chooses, bit i for keywords[i]. */
static unsigned chosen(void)
{
    const char *v = getenv("MSGVERB");
    unsigned set = 0, i;

    if (!v || !*v)
        return 31;
    for (;;) {
        size_t n = strcspn(v, ":");

        for (i = 0; i < 5; i++)
            if (strlen(keywords[i]) == n && !memcmp(v, keywords[i], n))
                break;
        if (i == 5)
            return 31;
        set |= 1u << i;
        if (!v[n])
            return set;
        v += n + 1;
    }
}

/* Writes the string s to the standard error stream; answers whether it failed. */
static int put(const char *s)
{
    return write(2, s, strlen(s)) < 0;
}

int fmtmsg(long classification, const char *label, int severity, const char *text, const char *action,
           const char *tag)
{
    const char *part[5];
    unsigned set = chosen(), i;
    int result = MM_OK, failed = 0, first = 0;

    part[0] = label;
    part[1] = severity >= MM_HALT && severity <= MM_INFO ? severities[severity - MM_HALT] : NULL;
    part[2] = text;
    part[3] = action;
    part[4] = tag;
    for (i = 0; i < 5; i++)
        if (!(set >> i & 1))
            part[i] = NULL;
    if (classification & MM_PRINT) {
        for (i = 0; i < 3; i++)
            if (part[i]) {
                if (first)
                    failed |= put(": ");
                failed |= put(part[i]);
                first = 1;
            }
        if (first)
            failed |= put("\n");
        if (part[3]) {
            failed |= put("TO FIX: ");
            failed |= put(part[3]);
            if (part[4])
                failed |= put(" ");
        }
        if (part[4])
            failed |= put(part[4]);
        if (part[3] || part[4])
            failed |= put("\n");
        if (failed)
            result = MM_NOMSG;
    }
    if (classification & MM_CONSOLE)
        result = result == MM_NOMSG ? MM_NOTOK : MM_NOCON;
    return result;
}
