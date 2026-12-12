// getnameinfo (POSIX.1-2024 getnameinfo, docs/libc.md § Sockets), with no name service: each line is
// the call's label, its answer and the node and service buffers ("#" where untouched). The numeric
// forms of an AF_INET and an AF_INET6 address and port, whatever the NI_ flags but NI_NAMEREQD, which
// is EAI_NONAME where a node is asked for; a scope identifier after '%'; node alone, service alone (a
// null buffer or a length of 0), and neither (EAI_NONAME). Then the edges: a flag that is none
// (EAI_BADFLAGS); another family, and a length shorter than the family's structure (EAI_FAMILY), a
// longer one being fine; buffers one byte short (EAI_OVERFLOW) and exactly long enough; port 0, the
// wildcard addresses, an IPv4-mapped address, the largest scope identifier, and an address that is
// not aligned.
#include "gai_prelude.h"
#include <string.h>
static char N[64], S[16];
static void gni(const char *label, const void *sa, socklen_t salen, char *node, socklen_t nlen,
                char *serv, socklen_t slen, int flags) {
    int r;
    strcpy(N, "#"); strcpy(S, "#");
    r = getnameinfo((const struct sockaddr *)sa, salen, node, nlen, serv, slen, flags);
    printf("%s: %s [%s] [%s]\n", label, eai(r), N, S);
}
int main(void) {
    struct sockaddr_in a4, z4;
    struct sockaddr_in6 a6, s6, z6, m6;
    struct sockaddr_storage big;
    struct sockaddr other;
    char raw[1 + sizeof(struct sockaddr_in6)];

    memset(&a4, 0, sizeof a4); a4.sin_family = AF_INET; a4.sin_port = htons(8080);
    inet_pton(AF_INET, "192.0.2.7", &a4.sin_addr);
    memset(&z4, 0, sizeof z4); z4.sin_family = AF_INET;
    memset(&a6, 0, sizeof a6); a6.sin6_family = AF_INET6; a6.sin6_port = htons(443);
    inet_pton(AF_INET6, "2001:db8::1", &a6.sin6_addr);
    memset(&s6, 0, sizeof s6); s6.sin6_family = AF_INET6; s6.sin6_port = htons(65535);
    inet_pton(AF_INET6, "fe80::1", &s6.sin6_addr); s6.sin6_scope_id = 5;
    memset(&z6, 0, sizeof z6); z6.sin6_family = AF_INET6;
    memset(&m6, 0, sizeof m6); m6.sin6_family = AF_INET6; m6.sin6_port = htons(1);
    inet_pton(AF_INET6, "::ffff:1.2.3.4", &m6.sin6_addr);
    memset(&big, 0, sizeof big); memcpy(&big, &a4, sizeof a4);
    memset(&other, 0, sizeof other);

    gni("v4", &a4, sizeof a4, N, 64, S, 16, 0);
    gni("v4 flags", &a4, sizeof a4, N, 64, S, 16,
        NI_NUMERICHOST | NI_NUMERICSERV | NI_NOFQDN | NI_DGRAM | NI_NUMERICSCOPE);
    gni("v6", &a6, sizeof a6, N, 64, S, 16, 0);
    gni("v6 scope", &s6, sizeof s6, N, 64, S, 16, 0);
    gni("v6 numericscope", &s6, sizeof s6, N, 64, S, 16, NI_NUMERICSCOPE);
    gni("node only", &a4, sizeof a4, N, 64, NULL, 16, 0);
    gni("node only by length", &a4, sizeof a4, N, 64, S, 0, 0);
    gni("service only", &a4, sizeof a4, NULL, 64, S, 16, 0);
    gni("service only by length", &a6, sizeof a6, N, 0, S, 16, 0);
    gni("neither", &a4, sizeof a4, NULL, 64, NULL, 16, 0);
    gni("neither by length", &a4, sizeof a4, N, 0, S, 0, 0);
    gni("namereqd", &a4, sizeof a4, N, 64, S, 16, NI_NAMEREQD);
    gni("namereqd v6", &a6, sizeof a6, N, 64, NULL, 0, NI_NAMEREQD);
    gni("namereqd service only", &a4, sizeof a4, NULL, 0, S, 16, NI_NAMEREQD);

    gni("bad flag", &a4, sizeof a4, N, 64, S, 16, 0x4000);
    other.sa_family = AF_UNIX;
    gni("unix", &other, sizeof other, N, 64, S, 16, 0);
    other.sa_family = AF_UNSPEC;
    gni("unspec", &other, sizeof other, N, 64, S, 16, 0);
    gni("v4 short", &a4, sizeof a4 - 1, N, 64, S, 16, 0);
    gni("v6 short", &a6, sizeof a6 - 1, N, 64, S, 16, 0);
    gni("v6 as long as v4", &a6, sizeof a4, N, 64, S, 16, 0);
    gni("length 0", &a4, 0, N, 64, S, 16, 0);
    gni("length 1", &a4, 1, N, 64, S, 16, 0);
    gni("v4 long", &big, sizeof big, N, 64, S, 16, 0);
    gni("node 9", &a4, sizeof a4, N, 9, S, 16, 0);
    gni("node 10", &a4, sizeof a4, N, 10, S, 16, 0);
    gni("node 1", &a4, sizeof a4, N, 1, NULL, 0, 0);
    gni("service 4", &a4, sizeof a4, N, 64, S, 4, 0);
    gni("service 5", &a4, sizeof a4, N, 64, S, 5, 0);
    gni("scope node 9", &s6, sizeof s6, N, 9, S, 6, 0);
    gni("scope node 10", &s6, sizeof s6, N, 10, S, 6, 0);
    gni("zero v4", &z4, sizeof z4, N, 64, S, 16, 0);
    gni("zero v6", &z6, sizeof z6, N, 64, S, 16, 0);
    gni("mapped", &m6, sizeof m6, N, 64, S, 16, 0);
    s6.sin6_scope_id = 4294967295ul;
    gni("scope max", &s6, sizeof s6, N, 64, S, 16, 0);
    memcpy(raw + 1, &a6, sizeof a6);
    gni("unaligned", raw + 1, sizeof a6, N, 64, S, 16, 0);
    return 0;
}
