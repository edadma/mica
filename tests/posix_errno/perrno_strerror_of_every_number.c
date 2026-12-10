// strerror of every error number errno.h defines is the message of glibc's strerror for it, printed
// here as the number, a space and the message, in ascending order of number (the two names that share a
// number, EAGAIN with EWOULDBLOCK and EOPNOTSUPP with ENOTSUP, once).
#include "test.h"
#include <errno.h>
#include <string.h>
#define M(x) pd(x); ps(strerror(x)); nl()
int main(void) {
    M(EPERM);
    M(ENOENT);
    M(ESRCH);
    M(EINTR);
    M(EIO);
    M(ENXIO);
    M(E2BIG);
    M(ENOEXEC);
    M(EBADF);
    M(ECHILD);
    M(EAGAIN);
    M(ENOMEM);
    M(EACCES);
    M(EFAULT);
    M(EBUSY);
    M(EEXIST);
    M(EXDEV);
    M(ENODEV);
    M(ENOTDIR);
    M(EISDIR);
    M(EINVAL);
    M(ENFILE);
    M(EMFILE);
    M(ENOTTY);
    M(ETXTBSY);
    M(EFBIG);
    M(ENOSPC);
    M(ESPIPE);
    M(EROFS);
    M(EMLINK);
    M(EPIPE);
    M(EDOM);
    M(ERANGE);
    M(EDEADLK);
    M(ENAMETOOLONG);
    M(ENOLCK);
    M(ENOSYS);
    M(ENOTEMPTY);
    M(ELOOP);
    M(ENOMSG);
    M(EIDRM);
    M(ENOLINK);
    M(EPROTO);
    M(EMULTIHOP);
    M(EBADMSG);
    M(EOVERFLOW);
    M(EILSEQ);
    M(ENOTSOCK);
    M(EDESTADDRREQ);
    M(EMSGSIZE);
    M(EPROTOTYPE);
    M(ENOPROTOOPT);
    M(EPROTONOSUPPORT);
    M(ESOCKTNOSUPPORT);
    M(EOPNOTSUPP);
    M(EAFNOSUPPORT);
    M(EADDRINUSE);
    M(EADDRNOTAVAIL);
    M(ENETDOWN);
    M(ENETUNREACH);
    M(ENETRESET);
    M(ECONNABORTED);
    M(ECONNRESET);
    M(ENOBUFS);
    M(EISCONN);
    M(ENOTCONN);
    M(ETIMEDOUT);
    M(ECONNREFUSED);
    M(EHOSTUNREACH);
    M(EALREADY);
    M(EINPROGRESS);
    M(ESTALE);
    M(EDQUOT);
    M(ECANCELED);
    M(EOWNERDEAD);
    M(ENOTRECOVERABLE);
    return 0;
}
