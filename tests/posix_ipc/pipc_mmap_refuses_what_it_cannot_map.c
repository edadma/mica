// What mmap cannot map it refuses with MAP_FAILED and its page's errno (POSIX.1-2024 mmap). EINVAL
// (22): a length of 0, flags with neither MAP_SHARED nor MAP_PRIVATE, or both. ENOTSUP (95):
// MAP_FIXED, private or shared; and any protection but PROT_WRITE and PROT_READ | PROT_WRITE (which
// the other program maps), since memory here can always be read and written and a write where
// PROT_WRITE was not asked for could not be stopped. A file: ENODEV (19) for an open one, no file being of
// a type mmap supports, whatever is asked of it; EINVAL for an offset that is negative or no
// multiple of the page; EBADF (9) for a descriptor that is not open. ENOMEM (12): a length the heap
// has no room for, and one that taken up to whole pages is no size_t. After them all a mapping can
// still be had. Each pair: whether the answer is MAP_FAILED, errno (0 before the call).
#include <sys/mman.h>
#include <errno.h>
#include <fcntl.h>
#include "test.h"
#include "fd_prelude.h"
#define M(len, prot, flags, fd, off) (errno = 0, pd(mmap(NULL, len, prot, flags, fd, off) == MAP_FAILED), pd(errno))
#define RW (PROT_READ | PROT_WRITE)
#define PA (MAP_PRIVATE | MAP_ANONYMOUS)
int main(void) {
    int fd = open("f", O_RDONLY);

    M(0, RW, PA, -1, 0); M(256, RW, MAP_ANONYMOUS, -1, 0); M(256, RW, MAP_SHARED | MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); eol();
    M(256, RW, PA | MAP_FIXED, -1, 0); M(256, RW, MAP_SHARED | MAP_ANONYMOUS | MAP_FIXED, -1, 0); eol();
    M(256, PROT_READ, PA, -1, 0); M(256, PROT_NONE, PA, -1, 0); M(256, RW | PROT_EXEC, PA, -1, 0); M(256, PROT_WRITE | PROT_EXEC, PA, -1, 0);
    M(256, PROT_READ, MAP_SHARED | MAP_ANONYMOUS, -1, 0); eol();
    M(256, RW, MAP_PRIVATE, fd, 0); M(256, PROT_READ, MAP_SHARED, fd, 0); M(5, PROT_READ, MAP_PRIVATE, fd, 256); eol();
    M(256, PROT_READ, MAP_PRIVATE, fd, -256); M(256, PROT_READ, MAP_PRIVATE, fd, 100); eol();
    M(256, PROT_READ, MAP_PRIVATE, -1, 0); M(256, PROT_READ, MAP_SHARED, 99, 0); eol();
    M(SIZE_MAX, RW, PA, -1, 0); M(SIZE_MAX - 300, RW, PA, -1, 0); eol();
    M(256, RW, PA, -1, 0); eol();
    return 0;
}
