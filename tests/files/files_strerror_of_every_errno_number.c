// `strerror` of every number of `errno.h` is the host C library's message for the same name, in the
// ABI table's order.
#include "test.h"
#include "files_prelude.h"
int main(void) { ps(strerror(EPERM)); nl(); ps(strerror(ENOTTY)); nl(); ps(strerror(ENOENT)); nl(); ps(strerror(ENOSPC)); nl(); ps(strerror(EIO)); nl(); ps(strerror(ESPIPE)); nl(); ps(strerror(EBADF)); nl(); ps(strerror(EDOM)); nl(); ps(strerror(ENOMEM)); nl(); ps(strerror(ERANGE)); nl(); ps(strerror(EACCES)); nl(); ps(strerror(ENAMETOOLONG)); nl(); ps(strerror(EEXIST)); nl(); ps(strerror(ENOSYS)); nl(); ps(strerror(ENOTDIR)); nl(); ps(strerror(ENOTEMPTY)); nl(); ps(strerror(EISDIR)); nl(); ps(strerror(EOVERFLOW)); nl(); ps(strerror(EINVAL)); nl(); ps(strerror(EILSEQ)); nl(); ps(strerror(EMFILE)); nl(); ps(strerror(EAFNOSUPPORT)); nl(); return 0; }
