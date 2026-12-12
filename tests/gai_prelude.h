/* For the getaddrinfo programs: gai() calls it and prints the call's label and its answer — the EAI_
   name of a failure (and whether *res was left alone), or each structure of the list on its own
   line: family, socket type, protocol, port, the address as text (an AF_INET6 scope identifier that
   is not 0 after '%'), and the canonical name or "-"; "BAD" ends a line whose ai_addrlen, ai_addr's
   family or ai_flags is not what it must be. The list is then freed. */
#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>

static const char *eai(int r) {
    switch (r) {
    case 0: return "0";
    case EAI_AGAIN: return "EAI_AGAIN";
    case EAI_BADFLAGS: return "EAI_BADFLAGS";
    case EAI_FAIL: return "EAI_FAIL";
    case EAI_FAMILY: return "EAI_FAMILY";
    case EAI_MEMORY: return "EAI_MEMORY";
    case EAI_NONAME: return "EAI_NONAME";
    case EAI_OVERFLOW: return "EAI_OVERFLOW";
    case EAI_SERVICE: return "EAI_SERVICE";
    case EAI_SOCKTYPE: return "EAI_SOCKTYPE";
    case EAI_SYSTEM: return "EAI_SYSTEM";
    }
    return "?";
}

static struct addrinfo gai_untouched;

static void gai_show(const struct addrinfo *ai) {
    char text[INET6_ADDRSTRLEN];
    const char *type = ai->ai_socktype == SOCK_STREAM ? "stream" : ai->ai_socktype == SOCK_DGRAM ? "dgram"
                     : ai->ai_socktype == SOCK_RAW ? "raw" : ai->ai_socktype == SOCK_SEQPACKET ? "seqpacket" : "?";
    int good = ai->ai_flags == 0 && ai->ai_addr->sa_family == ai->ai_family;
    if (ai->ai_family == AF_INET) {
        const struct sockaddr_in *in = (const struct sockaddr_in *)(const void *)ai->ai_addr;
        inet_ntop(AF_INET, &in->sin_addr, text, sizeof text);
        printf(" inet %s %d %u %s", type, ai->ai_protocol, (unsigned)ntohs(in->sin_port), text);
        good = good && ai->ai_addrlen == sizeof *in;
    } else {
        const struct sockaddr_in6 *in6 = (const struct sockaddr_in6 *)(const void *)ai->ai_addr;
        inet_ntop(AF_INET6, &in6->sin6_addr, text, sizeof text);
        printf(" inet6 %s %d %u %s", type, ai->ai_protocol, (unsigned)ntohs(in6->sin6_port), text);
        if (in6->sin6_scope_id != 0) printf("%%%lu", (unsigned long)in6->sin6_scope_id);
        good = good && ai->ai_addrlen == sizeof *in6 && in6->sin6_flowinfo == 0 && ai->ai_family == AF_INET6;
    }
    printf(" %s%s\n", ai->ai_canonname != NULL ? ai->ai_canonname : "-", good ? "" : " BAD");
}

static void gai(const char *label, const char *node, const char *serv, const struct addrinfo *hints) {
    struct addrinfo *res = &gai_untouched, *ai;
    int r = getaddrinfo(node, serv, hints, &res);
    if (r != 0) {
        printf("%s: %s%s\n", label, eai(r), res == &gai_untouched ? "" : " RES CHANGED");
        return;
    }
    printf("%s:\n", label);
    for (ai = res; ai != NULL; ai = ai->ai_next) gai_show(ai);
    freeaddrinfo(res);
}

/* Hints of the given flags, family, socket type and protocol, every other member 0. */
static const struct addrinfo *hint(int flags, int family, int socktype, int protocol) {
    static struct addrinfo h;
    h.ai_flags = flags; h.ai_family = family; h.ai_socktype = socktype; h.ai_protocol = protocol;
    return &h;
}
