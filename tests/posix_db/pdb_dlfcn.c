// dlfcn.h (POSIX.1-2024 dlopen, dlsym, dlclose, dlerror, dladdr; docs/libc.md § Databases and
// loading), over an image that is the only object and keeps no symbol table. Each line is a call's
// answer, errno after it (set to 7 before, and never touched), and what dlerror then gives, "-" for a
// null pointer. dlerror is null before any failure; a null file answers the image's handle at any
// mode, the same one each time, and leaves no message; a file — the empty string too — is not found;
// dlsym finds nothing in the image and refuses a handle dlopen never gave (a null one among them);
// dlclose of the image's handle answers 0 as often as asked and the handle stays good, and of any
// other -1; a message is given once, and of two failures the later one's; dladdr answers 0, leaves
// its structure alone and leaves no message, nor takes one away.
#include <dlfcn.h>
#include <errno.h>
#include <stdio.h>
static int other;
static const char *msg(void) {
    const char *s = dlerror();
    return s ? s : "-";
}
static void p(const char *what, int answer) {
    printf("%s %d %d %s\n", what, answer, errno, msg());
    errno = 7;
}
int main(void) {
    void *h, *g;
    Dl_info_t info = {"f", &other, "s", &other};
    errno = 7;
    printf("first %s\n", msg());
    h = dlopen(NULL, RTLD_NOW);
    p("open-null", h != NULL);
    g = dlopen(NULL, RTLD_LAZY | RTLD_GLOBAL);
    p("open-null-again", g == h);
    p("open-null-mode0", dlopen(NULL, 0) == h);
    p("open-file", dlopen("libm.so", RTLD_NOW) == NULL);
    p("open-empty", dlopen("", RTLD_LAZY | RTLD_LOCAL) == NULL);
    p("sym", dlsym(h, "main") == NULL);
    p("sym-empty", dlsym(h, "") == NULL);
    p("sym-other", dlsym(&other, "main") == NULL);
    p("sym-nullhandle", dlsym(NULL, "main") == NULL);
    p("close", dlclose(h));
    p("close-again", dlclose(h));
    p("sym-after-close", dlsym(h, "printf") == NULL);
    p("close-other", dlclose(&other));
    p("close-null", dlclose(NULL));
    dlopen("a.so", RTLD_NOW);
    dlsym(h, "x");
    printf("later %s\n", msg());
    printf("once %s\n", msg());
    dlclose(&other);
    dlclose(h);
    printf("kept %s\n", msg());
    p("addr", dladdr(&other, &info));
    printf("info %d %d %d %d\n", info.dli_fname[0] == 'f', info.dli_fbase == (void *)&other,
           info.dli_sname[0] == 's', info.dli_saddr == (void *)&other);
    dlsym(h, "x");
    printf("addr-keeps %d %s\n", dladdr(h, &info), msg());
    printf("modes %d %d %d\n", RTLD_LAZY != RTLD_NOW, RTLD_GLOBAL != RTLD_LOCAL,
           ((RTLD_LAZY | RTLD_NOW) & (RTLD_GLOBAL | RTLD_LOCAL)) == 0);
    return 0;
}
