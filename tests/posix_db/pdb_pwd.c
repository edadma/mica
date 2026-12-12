// pwd.h (POSIX.1-2024 getpwnam, getpwuid, getpwnam_r, getpwuid_r, getpwent, setpwent, endpwent;
// docs/libc.md § Databases and loading), over a user database that is empty. getpwnam and getpwuid
// answer a null pointer with errno as it was (7) — for "root" and uid 0 too, for the empty name and
// for the largest uid; the _r forms answer 0 with *result made null (it held the structure's address
// before), errno as it was, the structure and the buffer left as given, and do so with a buffer of
// no bytes rather than ERANGE; getpwent answers a null pointer before setpwent, after it and after
// endpwent. Then struct passwd's members with the types POSIX names.
#include <pwd.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
static struct passwd pw;
static char buf[16];
static struct passwd *result;
static void r(const char *what, int answer) {
    printf("%s %d %d %d %s %u %c\n", what, answer, result == NULL, errno, pw.pw_name, pw.pw_uid, buf[0]);
    errno = 7;
}
int main(void) {
    static char name[] = "nobody", dir[] = "/", shell[] = "/bin/sh";
    char **pname = &pw.pw_name, **pdir = &pw.pw_dir, **pshell = &pw.pw_shell;
    uid_t *puid = &pw.pw_uid;
    gid_t *pgid = &pw.pw_gid;
    size_t n = sizeof buf;

    *pname = name; *pdir = dir; *pshell = shell; *puid = 65534u; *pgid = 65533u;
    memset(buf, '#', sizeof buf);
    errno = 7;
    printf("nam %d %d %d %d\n", getpwnam("root") == NULL, getpwnam("") == NULL, getpwnam("nobody") == NULL, errno);
    printf("uid %d %d %d %d\n", getpwuid(0) == NULL, getpwuid(1) == NULL, getpwuid((uid_t)-1) == NULL, errno);
    result = &pw; r("nam_r", getpwnam_r("root", &pw, buf, n, &result));
    result = &pw; r("nam_r-empty", getpwnam_r("", &pw, buf, n, &result));
    result = &pw; r("nam_r-nobuf", getpwnam_r("root", &pw, buf, 0, &result));
    result = &pw; r("uid_r", getpwuid_r(0, &pw, buf, n, &result));
    result = &pw; r("uid_r-max", getpwuid_r((uid_t)-1, &pw, buf, n, &result));
    result = &pw; r("uid_r-nobuf", getpwuid_r(0, &pw, buf, 0, &result));
    printf("ent %d", getpwent() == NULL);
    setpwent();
    printf(" %d %d", getpwent() == NULL, getpwent() == NULL);
    endpwent();
    printf(" %d %d\n", getpwent() == NULL, errno);
    printf("given %s %u %u %s %s\n", pw.pw_name, pw.pw_uid, pw.pw_gid, pw.pw_dir, pw.pw_shell);
    return 0;
}
