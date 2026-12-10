// fcntl.h, unistd.h and time.h, then sys/stat.h, compile together, the other order of
// pstat_headers_together_1: the bytes of mode_t, off_t and struct stat, and the permission bits as
// both headers spell them.
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <sys/stat.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "stat_prelude.h"
int main(void) {
    pu(sizeof(mode_t)); pu(sizeof(off_t)); pu(sizeof(struct stat)); eol();
    po(S_IRWXU); po(S_IRUSR); po(S_IWUSR); po(S_IXUSR); po(S_IRWXG); po(S_IRGRP); po(S_IWGRP); po(S_IXGRP);
    po(S_IRWXO); po(S_IROTH); po(S_IWOTH); po(S_IXOTH); eol();
    return 0;
}
