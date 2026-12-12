// grp.h (POSIX.1-2024 getgrgid, getgrnam, getgrgid_r, getgrnam_r, getgrent, setgrent, endgrent;
// docs/libc.md § Databases and loading), over a group database that is empty. getgrnam and getgrgid
// answer a null pointer with errno as it was (7) — for "root" and gid 0 too, for the empty name and
// for the largest gid; the _r forms answer 0 with *result made null (it held the structure's address
// before), errno as it was, the structure and the buffer left as given, and do so with a buffer of
// no bytes rather than ERANGE; getgrent answers a null pointer before setgrent, after it and after
// endgrent. Then struct group's members with the types POSIX names.
#include <grp.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
static struct group gr;
static char buf[16];
static struct group *result;
static void r(const char *what, int answer) {
    printf("%s %d %d %d %s %u %c\n", what, answer, result == NULL, errno, gr.gr_name, gr.gr_gid, buf[0]);
    errno = 7;
}
int main(void) {
    static char name[] = "wheel", member[] = "root";
    static char *members[] = {member, NULL};
    char **pname = &gr.gr_name, ***pmem = &gr.gr_mem;
    gid_t *pgid = &gr.gr_gid;
    size_t n = sizeof buf;

    *pname = name; *pmem = members; *pgid = 65533u;
    memset(buf, '#', sizeof buf);
    errno = 7;
    printf("nam %d %d %d %d\n", getgrnam("root") == NULL, getgrnam("") == NULL, getgrnam("wheel") == NULL, errno);
    printf("gid %d %d %d %d\n", getgrgid(0) == NULL, getgrgid(1) == NULL, getgrgid((gid_t)-1) == NULL, errno);
    result = &gr; r("nam_r", getgrnam_r("root", &gr, buf, n, &result));
    result = &gr; r("nam_r-empty", getgrnam_r("", &gr, buf, n, &result));
    result = &gr; r("nam_r-nobuf", getgrnam_r("root", &gr, buf, 0, &result));
    result = &gr; r("gid_r", getgrgid_r(0, &gr, buf, n, &result));
    result = &gr; r("gid_r-max", getgrgid_r((gid_t)-1, &gr, buf, n, &result));
    result = &gr; r("gid_r-nobuf", getgrgid_r(0, &gr, buf, 0, &result));
    printf("ent %d", getgrent() == NULL);
    setgrent();
    printf(" %d %d", getgrent() == NULL, getgrent() == NULL);
    endgrent();
    printf(" %d %d\n", getgrent() == NULL, errno);
    printf("given %s %u %s %d\n", gr.gr_name, gr.gr_gid, gr.gr_mem[0], gr.gr_mem[1] == NULL);
    return 0;
}
