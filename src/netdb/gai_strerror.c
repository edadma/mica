/* gai_strerror: the message of a getaddrinfo or getnameinfo error (POSIX.1-2024 gai_strerror,
   docs/libc.md § Sockets). Each EAI_ value has its own; any other number, 0 among them, "Unknown
   error". The strings are constant and never change. */
#include <netdb.h>

const char *gai_strerror(int ecode)
{
    switch (ecode) {
    case EAI_BADFLAGS:
        return "Invalid flags";
    case EAI_NONAME:
        return "Name does not resolve";
    case EAI_AGAIN:
        return "Temporary failure in name resolution";
    case EAI_FAIL:
        return "Non-recoverable failure in name resolution";
    case EAI_FAMILY:
        return "Address family not recognized";
    case EAI_SOCKTYPE:
        return "Socket type not recognized";
    case EAI_SERVICE:
        return "Service not recognized for socket type";
    case EAI_MEMORY:
        return "Out of memory";
    case EAI_SYSTEM:
        return "System error";
    case EAI_OVERFLOW:
        return "Argument buffer overflow";
    }
    return "Unknown error";
}
