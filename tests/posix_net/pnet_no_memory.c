// getaddrinfo and if_nameindex with no memory (POSIX.1-2024, docs/libc.md § Sockets). The heap is
// filled with blocks of 64 bytes, then of 16, of a pointer and of 1, so that nothing is left: getaddrinfo
// answers EAI_MEMORY leaving *res alone, and if_nameindex a null pointer with ENOBUFS. With the second
// 64-byte block freed there is room for one structure and not for a canonical name of 51 bytes after
// it (EAI_MEMORY, the structure freed again: the same call without AI_CANONNAME then succeeds, twice
// over); with room for one structure and two asked for, EAI_MEMORY again. The answers are printed
// after the blocks are given back.
#include <net/if.h>
#include <netdb.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
struct block { struct block *next; };
static struct block *fill(size_t size, struct block *list) {
    struct block *b;
    while ((b = malloc(size)) != NULL) { b->next = list; list = b; }
    return list;
}
int main(void) {
    static const char name[] = "0000:0000:0000:0000:0000:0000:0000:0001%2147483647";
    struct addrinfo marker, *res = &marker, hints = { 0 }, *one = NULL;
    struct block *big, *small, *second;
    struct if_nameindex *list;
    int r[6], e, kept;

    printf("start\n");
    big = fill(64, NULL);
    small = fill(sizeof(struct block), fill(16, NULL));
    while (malloc(1) != NULL) { }
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_family = AF_INET6;
    r[0] = getaddrinfo("::1", "80", &hints, &res);
    kept = res == &marker;
    errno = 0; list = if_nameindex(); e = errno;

    second = big->next; big->next = second->next; free(second);
    hints.ai_flags = AI_CANONNAME;
    r[1] = getaddrinfo(name, NULL, &hints, &res);
    kept = kept && res == &marker;
    hints.ai_flags = 0;
    r[2] = getaddrinfo(name, NULL, &hints, &one);
    freeaddrinfo(one);
    r[3] = getaddrinfo(name, NULL, &hints, &one);
    freeaddrinfo(one);
    hints.ai_socktype = 0;
    r[4] = getaddrinfo("::1", NULL, &hints, &res);
    kept = kept && res == &marker;
    hints.ai_socktype = SOCK_STREAM;
    r[5] = getaddrinfo("::1", NULL, &hints, &one);
    freeaddrinfo(one);

    while (big != NULL) { struct block *n = big->next; free(big); big = n; }
    while (small != NULL) { struct block *n = small->next; free(small); small = n; }
    printf("%d %d %d %d %d %d\n", r[0] == EAI_MEMORY, r[1] == EAI_MEMORY, r[2], r[3], r[4] == EAI_MEMORY, r[5]);
    printf("%d %d %d\n", kept, list == NULL, e == ENOBUFS);
    return 0;
}
