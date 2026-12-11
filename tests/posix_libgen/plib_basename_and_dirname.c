// Each path's base name and directory, `|` between them, each function given its own copy: an empty
// string, '/'s alone (`//` is `/`, yalibc's choice where POSIX lets it choose), trailing '/'s, '/'s
// doubled between components, no '/' at all, `.` and `..`, which are names like any other, and a `..`
// before the last component, which stays (POSIX.1-2024 basename, dirname).
#include "test.h"
#include "posix_prelude.h"
#include <libgen.h>
static void t(const char *in) { char b[16], d[16]; strcpy(b, in); strcpy(d, in); ps(basename(b)); putchar('|'); ps(dirname(d)); putchar(' '); }
int main(void) {
    t(""); t("/"); t("//"); t("///"); t("usr/"); t("a//b//"); t("usr"); nl();
    t("/usr/lib"); t("/usr/"); t("//a"); t("a/b/c"); t("."); t(".."); t("/a/../b"); t("a/b//"); nl();
    return 0;
}
