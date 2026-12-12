// `fmtmsg` writes "label: SEVERITY: text" and "TO FIX: action tag" to the standard error stream for
// MM_PRINT, leaving out each null component with its separator, the severity MM_NOSEV and one it
// does not know, and a line with nothing on it; the other classification bits change nothing. There
// is no console: MM_CONSOLE alone answers MM_NOCON (4) and writes nothing, and with MM_PRINT the
// message is written and the answer is still MM_NOCON. MSGVERB chooses the components, and chooses
// them all when it is empty or holds a word that is no keyword (POSIX.1-2024 fmtmsg).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <fmtmsg.h>
static int all(void) { return fmtmsg(MM_PRINT, "l", MM_ERROR, "t", "a", "g"); }
int main(void) {
    pd(fmtmsg(MM_PRINT, "XSI:cat", MM_ERROR, "illegal option", "refer to cat in user's reference manual", "XSI:cat:001"));
    pd(fmtmsg(MM_PRINT, MM_NULLLBL, MM_WARNING, "low", MM_NULLACT, MM_NULLTAG));
    pd(fmtmsg(MM_PRINT, "l", MM_NOSEV, MM_NULLTXT, MM_NULLACT, "t:1"));
    pd(fmtmsg(MM_PRINT, "l", MM_HALT, "t", "do", MM_NULLTAG));
    pd(fmtmsg(MM_PRINT, MM_NULLLBL, MM_INFO, MM_NULLTXT, MM_NULLACT, MM_NULLTAG));
    pd(fmtmsg(MM_PRINT, MM_NULLLBL, MM_NULLSEV, MM_NULLTXT, MM_NULLACT, MM_NULLTAG));
    pd(fmtmsg(MM_PRINT | MM_CONSOLE, "b", 9, "both", MM_NULLACT, MM_NULLTAG));
    pd(fmtmsg(MM_CONSOLE, "c", MM_ERROR, "console", MM_NULLACT, MM_NULLTAG));
    pd(fmtmsg(MM_NULLMC, "n", MM_ERROR, "none", MM_NULLACT, MM_NULLTAG));
    pd(fmtmsg(MM_PRINT | MM_HARD | MM_APPL | MM_RECOVER, "h", MM_ERROR, "x", MM_NULLACT, MM_NULLTAG)); nl();
    setenv("MSGVERB", "text:severity", 1); pd(all());
    setenv("MSGVERB", "action:tag", 1); pd(all());
    setenv("MSGVERB", "tag", 1); pd(all());
    setenv("MSGVERB", "label:bogus", 1); pd(all());
    setenv("MSGVERB", "", 1); pd(all());
    setenv("MSGVERB", "text:", 1); pd(all());
    setenv("MSGVERB", "tex", 1); pd(all()); nl();
    return 0;
}
