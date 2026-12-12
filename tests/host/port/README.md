# The host port

The port directory `tests/run.sysl` builds yalibc over, so that the suite runs natively. It is test
support, not a shipped port: a port lives with its consumer.

| | |
|---|---|
| `include/` | `errno.h` (the `int` the stubs store into; Linux's numbers), `fcntl.h`, `setjmp.h`, `yalibc_host.h` (the configuration header) |
| `src/__port.h` | the one header the core includes: the stubs, their word types, the buffers' sizes, `_clock`'s rate, `uname`'s machine ("host") |
| `src/_*.c` | the system stubs, one a member, so a program defining its own `_time` or `_clock` links its own |
| `src/setjmp.S` | `setjmp` and `longjmp` for arm64 |
| `src/sigsetjmp.S` | `sigsetjmp` for arm64, a member of its own: it saves as `setjmp` does and branches to the core's `__yalibc_sigsetjmp` |
| `src/__yalibc_host_start.c` | the program's entry and `errno` |
| `src/__yalibc_host_second_names.c` | the `long double` functions, `nearbyint`, `ldexp`, `nexttoward` |
| `values` | the header templates' values for LP64, `NAME=value` a line |
| `sys/host_sys.c`, `sys/host_sys.h` | the host's services |

## How a stub reaches the host

yalibc defines `write`, `open`, `malloc`, `exit` and the rest, so a stub cannot call the host's
function of that name from inside the program: the name would bind to yalibc's. `sys/host_sys.c` is
therefore the only file compiled against the host's headers, and it is linked into a **dynamic
library of its own**. Inside it `write` binds to the host's C library (on macOS a library's
references bind to the libraries it was linked with, never to the program's definitions), and it
exports only `__yalibc_host_sys_*` functions over base types, which answer a negative yalibc error
number on failure. The stubs in `src/` are compiled against yalibc's headers and call those. A program
is linked with `-e ___yalibc_host_start`, so what `main` returns goes to yalibc's `exit`, which
flushes yalibc's streams, and not to the host's.

This holds on macOS. On Linux a shared object's references are bound to the program's definitions
first, so the services there need raw system calls or a static link; the port is not built for it.

## What a test controls

The runner starts each program with no environment but these, which the services read (a program's
own `getenv` sees none of them):

| variable | what it says |
|---|---|
| `YALIBC_TEST_ROOT` | the directory file paths are served beneath (a copy of `<name>.files/`); unset, every path is `EACCES`. A path with a `..` is `EACCES` |
| `YALIBC_TEST_TIME` | `<name>.time`: the calendar time at the program's start; unset, the host's at that moment |
| `YALIBC_TEST_TTYS` | `<name>.ttys`: the standard streams that are terminals, separated by commas |
| `YALIBC_TEST_HEAP` | the bytes of the heap `_sbrk` hands out; unset, 1 MiB |

Descriptors are numbered by the services, 3 upward and 16 at most, whatever the host process holds.
`_abort` ends the program with status 134. The standard streams are a console: `_lseek` of one is
`ESPIPE`, whatever the runner gave the process for it. A directory does not open (`EISDIR`, the
stubs' contract, where the host would open one for reading) and `_unlink` of one is `EISDIR`,
Linux's answer as the error numbers are Linux's.

The clock is not the host's. `_clock` counts cycles at 300,000 a second (`__YALIBC_CYCLES_PER_SECOND`,
the rate the suite's expectations name), one for each reading the program takes of `_clock` or `_time`,
and `_time` is the time at the start plus the whole seconds that count has made. So a program prints
the same on every run, no two readings are equal, and `sleep(1)` is 300,000 readings and no second of
the host's. What follows is that time passes only where a program reads it: a program expecting a
loop of its own to take time is in `tests/host/skip`.
