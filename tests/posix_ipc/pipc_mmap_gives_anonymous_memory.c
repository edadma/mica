// mmap's anonymous private memory and what munmap, mprotect and msync make of it (POSIX.1-2024).
// A page is sysconf(_SC_PAGESIZE) bytes, 256. Two mappings, of 1 byte and of 300 with a hint, a
// descriptor and an offset that are not read, are different memory, each on a page boundary, whole
// pages (256 and 512 bytes) of zeros that can be written, errno left as it was (7). MAP_SHARED
// anonymous memory is given as private is, one process being unable to tell them apart, and
// PROT_WRITE alone is a protection mmap must support: three more mappings, shared, write-only, and
// both, are memory of their own, zeroed, written, read back and unmapped.
// mprotect: PROT_READ | PROT_WRITE on pages of a mapping, or on no page, is 0, and so is PROT_WRITE
// alone; any other protection is ENOTSUP (95), a write being impossible to stop; an address off a
// page boundary EINVAL (22); pages not all one mapping's ENOMEM (12).
// msync: 0 on pages of a mapping with MS_SYNC, MS_ASYNC, MS_INVALIDATE beside one, or none; both
// MS_SYNC and MS_ASYNC, a bit that is no flag, and an address off a boundary are EINVAL; pages not
// all one mapping's ENOMEM. Memory mmap never gave is ENOMEM to both, and munmap of it does nothing, 0.
// munmap: a length of 0, an address off a boundary, part of a mapping, and a range reaching past
// one are EINVAL and unmap nothing; the whole mapping, its length given in bytes, is 0, and so is
// unmapping it again, when it is no mapping's. Unmapped memory goes back to the heap: 80 mappings of
// 1024 bytes, each filled and unmapped before the next, all succeed in 64K of address space, each
// zeroed again. Each pair: the answer, errno (0 before the call).
#include <sys/mman.h>
#include <errno.h>
#include <unistd.h>
#include "test.h"
#include "fd_prelude.h"
#define E(x) (errno = 0, pd((int16_t)(x)), pd(errno))
#define RW (PROT_READ | PROT_WRITE)
static int zero(const char *p, unsigned n) { unsigned i; for (i = 0; i < n; i++) if (p[i]) return 0; return 1; }
static char own[600];
int main(void) {
    char *p, *q, *r, *w, *v, *s = own + (256 - (uintptr_t)own % 256) % 256;
    int i, bad = 0;

    pd((int16_t)sysconf(_SC_PAGESIZE)); eol();
    errno = 7;
    p = mmap(NULL, 1, RW, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    q = mmap((void *)1, 300, RW, MAP_PRIVATE | MAP_ANON, 99, 12345);
    pd(p != MAP_FAILED); pd(q != MAP_FAILED); pd(p != q); pd((int16_t)((uintptr_t)p % 256)); pd((int16_t)((uintptr_t)q % 256));
    pd(zero(p, 256)); pd(zero(q, 512)); pd(errno); eol();
    memset(p, 'x', 256); memset(q, 'y', 512); pd(p[255] == 'x'); pd(q[0] == 'y'); pd(q[511] == 'y'); eol();

    r = mmap(NULL, 300, RW, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    w = mmap(NULL, 1, PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    v = mmap(NULL, 1, PROT_WRITE, MAP_SHARED | MAP_ANON, -1, 0);
    pd(r != MAP_FAILED); pd(w != MAP_FAILED); pd(v != MAP_FAILED); pd(r != q && w != r && v != w);
    pd((int16_t)((uintptr_t)r % 256)); pd(zero(r, 512)); pd(zero(w, 256)); pd(zero(v, 256)); pd(errno); eol();
    memset(r, 's', 512); w[255] = 'w'; v[0] = 'v'; pd(r[511] == 's'); pd(w[255] == 'w'); pd(v[0] == 'v');
    E(munmap(r, 512)); E(munmap(w, 256)); E(munmap(v, 1)); eol();

    E(mprotect(q, 512, RW)); E(mprotect(q + 256, 1, RW)); E(mprotect(q, 0, RW)); E(mprotect(q, 512, PROT_WRITE)); eol();
    E(mprotect(q, 512, PROT_READ)); E(mprotect(q, 512, PROT_NONE)); E(mprotect(q, 512, RW | PROT_EXEC)); E(mprotect(q, 512, PROT_EXEC)); eol();
    E(mprotect(q + 1, 10, RW)); E(mprotect(q, 513, RW)); E(mprotect(q + 256, 512, RW)); eol();

    E(msync(q, 512, MS_SYNC)); E(msync(q, 100, MS_ASYNC)); E(msync(q + 256, 256, MS_SYNC | MS_INVALIDATE)); E(msync(q, 512, 0)); eol();
    E(msync(q, 512, MS_SYNC | MS_ASYNC)); E(msync(q, 512, 8)); E(msync(q + 3, 4, MS_SYNC)); E(msync(q, 600, MS_SYNC)); eol();

    E(mprotect(s, 1, RW)); E(msync(s, 1, MS_SYNC)); E(munmap(s, 256)); eol();

    E(munmap(q, 0)); E(munmap(q + 1, 512)); E(munmap(q, 256)); E(munmap(q + 256, 256)); E(munmap(q, 1024)); eol();
    pd(q[0] == 'y'); pd(q[511] == 'y'); E(mprotect(q, 512, RW)); eol();
    E(munmap(q, 300)); E(munmap(q, 300)); E(munmap(p, 256)); eol();

    for (i = 0; i < 80; i++) {
        p = mmap(NULL, 1024, RW, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED || !zero(p, 1024)) { bad++; continue; }
        memset(p, 'z', 1024);
        if (munmap(p, 1000) != 0) bad++;
    }
    pd(bad); eol();
    return 0;
}
