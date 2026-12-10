// Every name POSIX.1-2024's <errno.h> defines is defined, with Linux's number (errno(3)); EAGAIN and
// EWOULDBLOCK are one number, as are EOPNOTSUPP and ENOTSUP, as Linux has them. Each name is printed
// with its value, in the page's alphabetical order.
#include "test.h"
#include <errno.h>
#define N(x) ps(#x " "); pd(x); nl()
int main(void) {
    N(E2BIG);
    N(EACCES);
    N(EADDRINUSE);
    N(EADDRNOTAVAIL);
    N(EAFNOSUPPORT);
    N(EAGAIN);
    N(EALREADY);
    N(EBADF);
    N(EBADMSG);
    N(EBUSY);
    N(ECANCELED);
    N(ECHILD);
    N(ECONNABORTED);
    N(ECONNREFUSED);
    N(ECONNRESET);
    N(EDEADLK);
    N(EDESTADDRREQ);
    N(EDOM);
    N(EDQUOT);
    N(EEXIST);
    N(EFAULT);
    N(EFBIG);
    N(EHOSTUNREACH);
    N(EIDRM);
    N(EILSEQ);
    N(EINPROGRESS);
    N(EINTR);
    N(EINVAL);
    N(EIO);
    N(EISCONN);
    N(EISDIR);
    N(ELOOP);
    N(EMFILE);
    N(EMLINK);
    N(EMSGSIZE);
    N(EMULTIHOP);
    N(ENAMETOOLONG);
    N(ENETDOWN);
    N(ENETRESET);
    N(ENETUNREACH);
    N(ENFILE);
    N(ENOBUFS);
    N(ENODEV);
    N(ENOENT);
    N(ENOEXEC);
    N(ENOLCK);
    N(ENOLINK);
    N(ENOMEM);
    N(ENOMSG);
    N(ENOPROTOOPT);
    N(ENOSPC);
    N(ENOSYS);
    N(ENOTCONN);
    N(ENOTDIR);
    N(ENOTEMPTY);
    N(ENOTRECOVERABLE);
    N(ENOTSOCK);
    N(ENOTSUP);
    N(ENOTTY);
    N(ENXIO);
    N(EOPNOTSUPP);
    N(EOVERFLOW);
    N(EOWNERDEAD);
    N(EPERM);
    N(EPIPE);
    N(EPROTO);
    N(EPROTONOSUPPORT);
    N(EPROTOTYPE);
    N(ERANGE);
    N(EROFS);
    N(ESOCKTNOSUPPORT);
    N(ESPIPE);
    N(ESRCH);
    N(ESTALE);
    N(ETIMEDOUT);
    N(ETXTBSY);
    N(EWOULDBLOCK);
    N(EXDEV);
    return 0;
}
