// uname's machine is the port's name, __port.h's __YALIBC_MACHINE: "bitty8".
#include "test.h"
#include <sys/utsname.h>
int main(void) {
    struct utsname n;

    memset(&n, '#', sizeof n);
    pd(uname(&n)); ps(n.sysname); ps(" on "); ps(n.machine); ps("."); nl();
    return 0;
}
