// No catalog is ever found: the six gettext functions answer the very msgid, or msgid_plural where n
// is not 1 (0, 2, and 65537, which is 1 in 16 bits), errno unchanged. `textdomain` starts at
// "messages", keeps a name, answers it for a null one, goes back to "messages" for an empty one and
// refuses one past TEXTDOMAIN_MAX with EINVAL (22), the domain kept; `bindtextdomain` and
// `bind_textdomain_codeset` keep a directory and a codeset for each domain apart
// (POSIX.1-2024 gettext, textdomain, bindtextdomain, bind_textdomain_codeset).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <libintl.h>
#include <limits.h>
#include <locale.h>
int main(void) {
    const char *a = "one", *b = "many";
    static char name[TEXTDOMAIN_MAX + 2];
    errno = 0;
    pd(gettext(a) == a); pd(dgettext("d", a) == a); pd(dcgettext("d", a, LC_ALL) == a); nl();
    pd(ngettext(a, b, 1) == a); pd(ngettext(a, b, 0) == b); pd(ngettext(a, b, 2) == b); pd(ngettext(a, b, 0x10001ul) == b); nl();
    pd(dngettext("d", a, b, 1) == a); pd(dngettext("d", a, b, 5) == b); pd(dcngettext("d", a, b, 1, LC_ALL) == a);
    pd(dcngettext("d", a, b, 0, LC_ALL) == b); pd(errno); nl();
    ps(textdomain(0)); nl();
    ps(textdomain("app")); ps(" "); ps(textdomain(0)); nl();
    ps(textdomain("")); nl();
    memset(name, 'a', TEXTDOMAIN_MAX + 1);
    textdomain("app"); errno = 0; pd(textdomain(name) == 0); pd(errno); ps(textdomain(0)); nl();
    name[TEXTDOMAIN_MAX] = 0; pd(strlen(textdomain(name))); nl();
    ps(bindtextdomain("app", 0)); nl();
    ps(bindtextdomain("app", "/opt/l")); ps(" "); ps(bindtextdomain("app", 0)); nl();
    ps(bindtextdomain("app", "/x")); ps(" "); ps(bindtextdomain("other", 0)); nl();
    pd(bindtextdomain(0, "/x") == 0); pd(bindtextdomain("", "/x") == 0); pd(bindtextdomain(0, 0) == 0); nl();
    pd(bind_textdomain_codeset("app", 0) == 0); ps(bind_textdomain_codeset("app", "UTF-8")); ps(" ");
    ps(bind_textdomain_codeset("app", 0)); ps(" "); ps(bindtextdomain("app", 0)); nl();
    pd(bind_textdomain_codeset("new", 0) == 0); ps(bind_textdomain_codeset("new", "ASCII")); ps(" ");
    ps(bindtextdomain("new", 0)); ps(" "); pd(bind_textdomain_codeset(0, "ASCII") == 0); nl();
    return 0;
}
