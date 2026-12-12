/* freeaddrinfo: free a list getaddrinfo returned (POSIX.1-2024 freeaddrinfo, docs/libc.md § Sockets).
   Each structure is one block of malloc's with its address, and its canonical name another, so any
   sublist may be freed by itself; a null pointer is an empty list. errno is left as it was. */
#include <netdb.h>
#include <stdlib.h>

void freeaddrinfo(struct addrinfo *ai)
{
    while (ai != NULL) {
        struct addrinfo *next = ai->ai_next;

        free(ai->ai_canonname);
        free(ai);
        ai = next;
    }
}
