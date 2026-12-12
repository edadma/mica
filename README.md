# yalibc

**yalibc** is a small C library, a C99 core with C17's headers — `string.h`, `ctype.h`, `stdlib.h` (with C11's `aligned_alloc`, `quick_exit` and `at_quick_exit`), `inttypes.h`, `stdio.h` (streams,
files, temporary files and the `printf` and `scanf` families with exact floating conversions), `math.h` (the exact functions and
the transcendental ones, each within 1 ulp, the float forms in float arithmetic of their own), `setjmp.h`, `assert.h`, `signal.h`, `locale.h` (the "C" locale), `time.h` (UTC, with a 64-bit `time_t`), `wchar.h` (its wide input and output and the wprintf and wscanf families among it) and `wctype.h` (UTF-8 multibyte characters, ASCII classified: where the port's `wchar_t` is of 16 bits, those of the Basic Multilingual Plane, at most three bytes, `MB_LEN_MAX` and `MB_CUR_MAX` 3; where it is wider — `WCHAR_MAX` above `0xFFFF`, read at compile time from the port's value — every character up to U+10FFFF, at most four bytes, the two limits 4; `WEOF` is `0xFFFF`, a noncharacter, at either width), C11's `uchar.h` (UTF-16 and UTF-32 over the same UTF-8 and the same characters: surrogate pairs and a `char32_t` past U+FFFF convert where `wchar_t` is wider than 16 bits and are encoding errors where it is not) and the freestanding headers, C11's `stdalign.h` and `stdnoreturn.h` among them, C11's `threads.h` (one thread: a second cannot be started, and the mutexes, condition variables, `call_once` and thread-specific storage serve the one there is), C17's `fenv.h` (one rounding direction and no exception flag, § fenv.h), `tgmath.h` (generic selections alone, § tgmath.h),
with POSIX.1-2024's functions that need no system — `strings.h`, `endian.h`, `arpa/inet.h` with
`netinet/in.h`, `sys/socket.h`, `netdb.h` and `net/if.h` (every interface, answering as a system
with no network does: no socket can be made, `getaddrinfo` and `getnameinfo` translate numeric
addresses and ports, the databases are empty and there is no interface), `libgen.h`, `search.h`, `fnmatch.h`, `regex.h`
(basic and extended regular expressions), `unistd.h`'s `getopt` and its configuration (`sysconf`,
`pathconf`, `fpathconf`, `confstr`; § Configuration), the types and constants of `sys/types.h`,
`sys/un.h`, `netinet/tcp.h`, `cpio.h` and `tar.h`, `poll.h`, `sys/select.h` and `termios.h` (§ Polling, § Terminals), the text and message headers `iconv.h`, `libintl.h`,
`nl_types.h`, `monetary.h`, `fmtmsg.h` and `syslog.h` (no catalogs and no logger: § Porting), and the additions to `wchar.h` (`wcsdup`, `wcslcpy`, `wcwidth`, `mbsnrtowcs` and the rest), to `string.h`, `stdlib.h` (the environment with `putenv` and `unistd.h`'s `environ`, `drand48`, `random`, `posix_memalign`, `getsubopt`, `a64l`),
`stdio.h` (`getline`, `asprintf`, memory streams, the stream locks and the `_unlocked` functions), `time.h` (`gmtime_r`, `strptime`, `timegm`) and
`math.h` (`signgam` and the Bessel functions `j0` … `yn`, § Bessel functions),
`dlfcn.h`, `ndbm.h`, `utmpx.h`, `pwd.h` and `grp.h` (no object to load and empty databases, § Databases and loading),
`dirent.h`, `glob.h`, `ftw.h` and `wordexp.h` (C over one function a port with directories supplies, `posix_getdents`; § Porting),
its locale objects (`locale_t`, `newlocale` and the functions ending `_l`, `langinfo.h`; § Locale objects),
and `signal.h`'s signals within the one process (`sigaction`, the mask and the pending set, `kill`, `sigqueue`, the waits, `alarm` and `pause`, `sig2str` and `str2sig`, `psiginfo`, `sigsetjmp`; § Porting),
the one process as POSIX sees it (`unistd.h`'s `fork`, `_Fork` and exec functions, which fail, the process, user and group ids, `getgroups`, `getlogin`, `gethostname`, `gethostid` and `nice`, `sys/wait.h`, `sys/resource.h`, `sys/times.h`, `sys/utsname.h`, and `stdio.h`'s `popen` and `pclose`; § Porting's families),
`spawn.h` (its attributes and file actions objects, real; `posix_spawn` and `posix_spawnp` answer EAGAIN, no second process existing; § Porting), `swab`, the functions with nothing beneath them, which fail as POSIX says (`getentropy`, `crypt`, `encrypt`, `setkey`: ENOSYS; `posix_openpt`: ENOSYS, `grantpt`, `unlockpt`: EINVAL, `ptsname`, `ptsname_r`: ENOTTY, each of the four EBADF for a descriptor that is not open),
`pthread.h`'s threads, cancellation, `pthread_once`, thread-specific data, thread attributes, mutexes, condition variables, read-write locks, barriers and spin locks over the one thread (`pthread_create` answers EAGAIN; relocking a held mutex that is not recursive answers EDEADLK and a timed lock of one ETIMEDOUT, never an endless wait, and so do a read-write lock or a spin lock the thread holds, `pthread_cond_wait` (EDEADLK) and its timed forms (ETIMEDOUT) and a barrier for more than one thread (EDEADLK; one for one thread lets it through as the serial thread); the thread runs under `SCHED_OTHER` at priority 0 and its processor-time clock is the process's; `pthread_atfork` keeps no handler, `fork` making no process — a port with processes replaces it together with `fork`; error numbers are returned and `errno` left alone; `tests/posix_pthread/`),
`semaphore.h` (an unnamed semaphore is its value: `sem_wait` at 0 answers EDEADLK and a timed wait ETIMEDOUT; named ones have no name space, § Porting; `tests/posix_semaphore/`) and `sched.h` (the one process under `SCHED_OTHER` at priority 0, which no call changes: `SCHED_FIFO` and `SCHED_RR` are EPERM; `tests/posix_sched/`), both setting `errno` —
and the POSIX functions over a port's system stubs: `unistd.h`'s `read`, `write`, `close`, `lseek`,
`isatty`, `unlink`, `_exit` and `sleep`, `fcntl.h`'s `open` and `creat`, `stdio.h`'s `fileno` and
`fdopen`, `time.h`'s clocks and sleeps (`clock_gettime`, `clock_getres`, `clock_nanosleep`,
`nanosleep`, C17's `timespec_get`), `sys/stat.h`'s `fstat`, `stat` and `lstat`, the paths and
file status of `unistd.h`, `sys/stat.h`, `sys/statvfs.h`, `sys/time.h`, `stdio.h` and `stdlib.h`
(`access`, `readlink`, `realpath`, `mkstemp`, the `*at` forms; the working directory, links,
ownership, modes, directories and file times, which fail with ENOSYS until a port serves them;
§ Porting), and the rest of the
descriptor functions (`dup`, `pipe`, `fcntl`, `openat`, `pread`, `readv` of `sys/uio.h`, `fsync`,
`lockf`, `umask`, `dprintf` and the others; § Porting), and memory, interprocess communication and asynchronous I/O as one process has them (`sys/mman.h`, the XSI `sys/ipc.h`, `sys/shm.h`, `sys/sem.h` and `sys/msg.h`, `mqueue.h`, `aio.h`, `devctl.h`; § Porting) — written as a portable core over a port, which each consumer keeps in its own repository (§ Porting).
It serves targets with an operating system and without one: a function that needs what a target
lacks fails with the `errno` POSIX prescribes, and each function is a member of the archive on its
own, so a program links only what it calls. From this directory `sysl run tests/run.sysl` builds the
whole library with the host's C compiler and runs its suite (`tests/README.md` § Running the suite).

## Layout

| Directory | What is in it |
| --- | --- |
| `include/` | the public headers, portable templates: a `@NAME@` is written in by the port's sysroot builder — `int`'s width, the types of `size_t`, `intptr_t`, `int16_t` and `int32_t`, `va_list`'s type (`@VA_LIST_TYPE@`: the type the compiler's `va_start` takes, `__builtin_va_list` for gcc and clang; `stdarg.h`'s macros are the compiler's `__builtin_va_` forms, and a compiler without them has its port supply `stdarg.h`), the limits, constants and printf and scanf length modifiers that go with them, `BUFSIZ`, `FOPEN_MAX`, `FILENAME_MAX`, and `@CONFIG_HEADER@`, the port's configuration header |
| `src/dlfcn/`, `src/ndbm/`, `src/utmpx/`, `src/pwd/`, `src/grp/` | `dlfcn.h`'s, `ndbm.h`'s, `utmpx.h`'s, `pwd.h`'s and `grp.h`'s functions, one to a file (§ Databases and loading) |
| `include/sys/`, `include/netinet/`, `include/arpa/`, `include/net/` | POSIX's `sys/socket.h`, `netinet/in.h`, `arpa/inet.h` and `net/if.h` (`netdb.h` is in `include/`), `sys/stat.h`, a file's status, `sys/wait.h`, `sys/resource.h`, `sys/times.h` and `sys/utsname.h`, the one process's, and the types and constants of `sys/types.h`, `sys/un.h` and `netinet/tcp.h`; `cpio.h` and `tar.h` are in `include/` |
| `src/ctype/`, `src/string/`, `src/strings/`, `src/stdlib/`, `src/stdio/`, `src/assert/`, `src/inttypes/`, `src/math/`, `src/signal/`, `src/locale/`, `src/langinfo/`, `src/time/`, `src/wchar/`, `src/wctype/`, `src/uchar/`, `src/endian/`, `src/arpa/`, `src/netinet/`, `src/libgen/`, `src/search/`, `src/fnmatch/`, `src/regex/`, `src/dirent/`, `src/glob/`, `src/ftw/`, `src/wordexp/`, `src/unistd/`, `src/fcntl/`, `src/sys/` (`sys/stat.h`'s, `sys/socket.h`'s, `sys/wait.h`'s, `sys/resource.h`'s, `sys/times.h`'s and `sys/utsname.h`'s), `src/net/` (`net/if.h`'s), `src/netdb/`, `src/threads/`, `src/fenv/`, `src/iconv/`, `src/libintl/`, `src/nl_types/`, `src/monetary/`, `src/fmtmsg/`, `src/syslog/`, `src/spawn/`, `src/pthread/`, `src/semaphore/`, `src/sched/`, `src/aio/`, `src/mqueue/`, `src/devctl/`, `src/poll/`, `src/termios/` | each header's functions, one to a file, with the internals only that header uses |
| `src/complex/` | `complex.h`'s functions, each × `f` and `l`, for a compiler with complex types (§ complex.h): not built where the compiler defines `__STDC_NO_COMPLEX__` |
| `src/stdatomic/` | `stdatomic.h`'s functions — the two fences and the four `atomic_flag` operations — for a compiler with atomic types (§ stdatomic.h): not built where the compiler defines `__STDC_NO_ATOMICS__` |
| `src/internal/` | what several headers share: `__fp.h`, `__stdio.h`, `__yalibc_pack.c`, `__yalibc_unpack.c`, `__yalibc_fpwork.c` |
| `src/manifest` | what the layout of `src/` does not say about which files make the library (§ The manifest) |
| `tests/` | yalibc's own suite: `tests/<area>/<name>.c` and the exact output it must print, with the helpers' headers at the top, and `tests/gen/`, the sysl oracles that compute the expectations of the sweeps and vectors (`tests/README.md`) |
| `tests/run.sysl`, `tests/host/` | yalibc's runner, which builds the whole library with the host's C compiler and runs the suite natively, and its support: `port/`, the stubs and values the suite needs on the host (test support, not a port the library ships), `toolchain`, the compiler's words, and `skip`, the programs whose expectations hold only for a target the host is not, each with its reason (`tests/README.md` § Running the suite) |
| `tests/complex/` | `complex.h` on the host: every special value of Annex G.6 for `cexp`, `clog`, `csqrt`, what `cpow` = `cexp(y clog x)` implies, `cproj`, `carg`, `cabs` and `conj`, each with its conjugate and × `f`/`l`, the branch cuts with both signed zeros, and the header (`I`, `CMPLX` in static initializers); `ccosh`, `csinh` and `ctanh` at every line of G.6.2.4–G.6.2.6 with their even/odd and conjugate symmetries, and `ccos`, `csin` and `ctan` at the same lines through iz (`cx_hyperbolic`, `cx_trig`); `casinh`, `catanh`, `cacosh` and `cacos` at every line of G.6.2.1–G.6.2.3 and G.6.1.1 with their symmetries, `casin` and `catan` through iz, each cut crossed with both signed zeros, the poles, and z on an axis against the real functions (`cx_inverse`); `cx_acc_*`, the oracle's, hold each function × `f` to D11's bound over ordinary values, the axes, moduli near 1, huge and tiny moduli, `cexp` near overflow, `cpow` to |y log x| of 2^12, the six trigonometric and hyperbolic functions past cosh's overflow, at huge imaginary parts, near π/2 and with `ctanh`'s large real parts, and the six inverse functions near ±1 and ±i, on and just off each cut, at |z| from 2^-1074 to 2^1024 and around the 2^27 switch, and at |x| near 1 with tiny y |
| `tests/mathhost/` | the float members on an LP64 host, each result's bits line for line what a target with a 32-bit `long` prints |
| `tests/bessel/` | the Bessel functions against an oracle's exact values (§ Bessel functions); their values at the edges and their errors are `tests/posix_math/`'s |
| `tests/fenv/`, `tests/fenvhost/` | `fenv.h` (§ fenv.h): the header alone and its macros in `#if`, every function's answer for 0, `FE_ALL_EXCEPT`, `FE_TONEAREST` and values naming nothing supported, and the environment round trips; `fenvhost/` runs the same programs on the host |
| `tests/stdinthost/` | `stdint.h`'s 32-bit types on an LP64 host, where they are `int` and `unsigned int`: their sizes and types, their limits' and constants' types, `inttypes.h`'s 32-bit `PRI` and `SCN` macros through the host's `printf` and `sscanf`, `char32_t`, `wint_t`'s limits, and the 32-bit byte swaps; and the pointer-width types, `long` and `unsigned long` there: `INTPTR_MIN` to `SIZE_MAX` with their types and values, in `#if` too, the `PTR` `PRI` and `SCN` macros, `limits.h`'s `LONG_MIN`, `LONG_MAX` and `ULONG_MAX`, and `SSIZE_MAX` |
| `tests/stdatomic/` | `stdatomic.h` on the host: every generic function, plain and explicit, on each of the 37 atomic types (`at_generics`); every order each operation takes, both fences as macro and function (`at_orders`); `atomic_flag`'s returns, both forms, each order, each argument evaluated once (`at_flag`); the lock-free macros in `#if`, each type's identity and `atomic_is_lock_free`, `kill_dependency`, `ATOMIC_VAR_INIT` (`at_header`); the header's namespace (`at_namespace`); pointers stepping by elements and structs and floats compared by representation (`at_pointer_struct`); and wraparound at both ends of each width, signed included (`at_wrap`). One thread only: the host runner links yalibc and the host's C library but no thread library a program could reach through yalibc's headers |
| `tests/tgmath/` | `tgmath.h` on real arguments, for any port: each of the 55 macros with a real function on a float, a double, a long double and an int, the function chosen shown by the type the call returns and by its value against that function called by name; every pair of those four for the macros of two generic arguments and every triple for `fma`; the arguments that are not generic (`tg_three`); every integer type, qualified lvalues, expressions, a macro's call inside another's, the name alone (`tg_types`); each argument evaluated once; and the header included alone (`tg_alone`) |
| `tests/tgmathhost/` | `tgmath.h` on the host: `tgmath/`'s programs with `complex.h` included (`tgh_*`) and again as a compiler defining `__STDC_NO_COMPLEX__` has them (`tgh_nc_*`, and `tgh_nc_header`: no name of `complex.h`'s taken); and `tgh_complex` — each of the 17 real-and-complex macros on the three complex types, `pow` over every pair of the three real types, an int and the three complex types, and `carg`, `cimag`, `conj`, `cproj` and `creal` on real, integer and complex arguments |

The core is plain C99, its headers C17: what C11 added (`_Noreturn` on the functions that do not
return, `static_assert`, `max_align_t`, `float.h`'s new macros, `aligned_alloc` and the quick exit) is
declared only to a program read as C11 or later (`__STDC_VERSION__ >= 201112L`), and `gets`, which C11
removed, only to one read as C99. `max_align_t` is a union of `long long`, `long double`, an object
pointer and a function pointer, as aligned as the most aligned of them, and the heap's unit is the
larger of that alignment and `sizeof(size_t)`, both taken from the compiler: every block is a header
of one unit — a `size_t`, padded where the alignment is greater — and a payload at a multiple of the
unit, so `malloc`'s result is aligned for any object type on every target and costs a target whose
alignments are all 1 or 2 nothing more than its `size_t` header. Every internal name of it begins `__yalibc_` (`__YALIBC_` for a macro); a port's
own names keep its target's prefix. It assumes an 8-bit `char`, two's complement, a 64-bit `long
long`, IEEE binary64 `double` and binary32 `float` with their bytes least significant first, and works
with `int` 16 or 32 bits and plain `char` either way.

## Bessel functions

`math.h` has POSIX.1-2024's XSI additions: `signgam`, an `int` that `lgamma` and `lgammaf` set to the
sign of Γ(x) (1, or −1 where Γ is negative) on every call, and the Bessel functions of the first and
second kinds, `j0`, `j1`, `jn`, `y0`, `y1` and `yn`. yalibc adds a float form of each, `j0f`, `j1f`,
`jnf`, `y0f`, `y1f` and `ynf`, which POSIX does not have: a library whose `double` is binary32 needs
them (there `j0` is `j0f`, as every `double` function is its float form), and they are the names
glibc, musl and the BSDs use. There is no `long double` form.

**Namespace.** yalibc's headers have no feature-test macros: each declares everything it has, the
POSIX names beside the ISO C ones, whatever `_POSIX_C_SOURCE` or `_XOPEN_SOURCE` says — so `math.h`
declares `signgam`, `j0` … `yn` and `j0f` … `ynf` unconditionally, as it does `M_PI`. None of them is
reserved by ISO C, and a strictly conforming C program that defines one of them itself with external
linkage and includes `math.h` meets yalibc's declaration, the float names like the POSIX ones. Each
function is a member of its own, so a program that does not include `math.h` and defines such a name
links its own definition and none of yalibc's.

**The exact tier** (`src/math/__yalibc_bessel.c`, `__yalibc_bessel_step.c`, `j0.c` … `yn.c`) works in
pairs of doubles throughout. Below 30, Miller's algorithm — the recurrence run downward from an order
where J is negligible, normalised by J0 + 2 J2 + 2 J4 + … = 1 — gives J0 and J1 with no cancellation,
and Neumann's expansions give Y0 and Y1 from the same values; from 30, Hankel's expansions with sin x
and cos x from the reduction `sin` and `cos` use, so an argument of any size is reduced exactly; `jn`
and `yn` come from the two by the recurrence, upward where it is stable and by Miller's algorithm
where the order is greater than x. The contract: **a result is within 1 ulp of the exact value, or,
where the value is smaller than 2^-8 of the size the function oscillates with there, sqrt(2/(πx))
(near one of its zeros), within 1 ulp of 2^-8 of that size.** The work is good to some 2^-66 of
that size, so a result loses its last bits only within about 2^-13 of a zero, relatively — at such
an x the value's last bits depend on more of x than a `double` holds in any case.

**The float functions** (`src/math/__yalibc_besself.c`, `j0f.c` … `ynf.c`) use the same method in
float arithmetic alone, with `sinf`, `cosf`, `logf` and `sqrtf`: no double arithmetic is linked. **The
small math tier's** double functions are those same sources compiled for `double`
(`__YALIBC_BESSEL_DOUBLE`, which each member of `src/math/small/` defines before including its source), with the tier's own `sin`, `cos`, `log` and `sqrt`. Both work in the
type's own precision, so their error is some ulps **of the value or of the size the function
oscillates with, whichever is greater** — near a zero the value itself has few good bits. Measured
over the oracle's vectors (61 arguments from 2^-20 to 1e300 for orders 0 and 1, those that are floats
for the float functions; 32 pairs of order and argument, orders −7 to 100, for `jn` and `yn`), the
furthest result is from the exact value, in those units:

| | `j0` | `j1` | `y0` | `y1` | `jn` | `yn` | the test's bound |
|---|---|---|---|---|---|---|---|
| exact tier | < 1 | < 1 | < 1 | < 1 | < 1 | < 1 | 1 (of the contract's unit) |
| small tier | 10.3 | 4.7 | 4.7 | 9.0 | 12.2 | 14.3 | 16 |
| float forms | 2.3 | 2.3 | 2.8 | 2.8 | 12.1 | 13.8 | 16 |

The oracle has since gained three arguments (2^-101, 35 and 41) and four pairs (orders 2 and 5 at
2^-101, order 100 at 1 and order 150 at 10), which reach the code those did not; they pass their
bounds, and the figures above were not measured again with them.

`jn`'s and `yn`'s larger figures are the recurrence's: each step up from orders 0 and 1 can lose a
part of an ulp. **So the bound of the float forms' and the small tier's `jn` and `yn` holds to order
100 only**: past it the error grows with the order — the small tier's `jn(150, 10)` is 41.5 units
from the exact value and its `yn(150, 10)` 86.6, and the tests leave such orders out for them. The
exact tier's contract holds at every order tested, 150 among them.

**Errors**, as POSIX has them: the second kind at 0 is a pole, −`HUGE_VAL` with `ERANGE`
(+`HUGE_VAL` for a negative odd order); at a negative x a domain error, a NaN with `EDOM`; a `yn` too
great to represent is −`HUGE_VAL` with `ERANGE`, and a `jn` too small is 0 with `ERANGE`; a NaN
argument answers a NaN and sets nothing; at +∞ every one is 0.

**Tests.** `tests/gen/bessel.sysl` is the oracle: it computes each vector's value in fixed point of
720 bits by formulas that are not the library's (the ascending series to 200, Hankel's expansions to
their 300th term past it), and writes `tests/bessel/` — the exact tier's vectors shared out over ten
programs, since the pairs are slow where the arithmetic is in software, the small tier's and the float functions'.
`tests/posix_math/` holds the values, the
symmetries and every error above, for the exact tier, the small tier and a binary32 `double`, and
`signgam`.

**Porting.** The Bessel functions and `signgam` are portable C over `math.h`'s other functions: a
port supplies nothing for them, and a library built without the transcendental functions is built
without them.

## complex.h

`complex.h` is written for a compiler that has complex types: `complex`, `_Complex_I` and `I` (a
`float complex` constant, there being no imaginary type — Annex G is not claimed, so neither
`imaginary` nor `_Imaginary_I` is defined), `CMPLX`, `CMPLXF` and `CMPLXL` (clang's
`__builtin_complex`: neither part changed, so an infinite, NaN or −0 imaginary part stays as given,
and each initializes an object of static storage duration), and `creal`, `cimag`, `conj`, `cproj`,
`carg`, `cabs`, `cexp`, `clog`, `csqrt`, `cpow`, `ccosh`, `csinh`, `ctanh`, `ccos`, `csin`,
`ctan`, `cacosh`, `casinh`, `catanh`, `cacos`, `casin` and `catan`, each with its `f` and `l` forms
(`long double` is binary64, so each `l` function is its `double` one) — all 66 of §7.3, on the host. They are computed from yalibc's own `math.h`: `cabs` is `hypot`, `carg` is `atan2`,
and the rest use `exp`, `log`, `log1p`, `sqrt`, `hypot`, `atan2`, `cos`, `sin`, `tan`, `cosh`,
`sinh` and `tanh`, and `cpow`, `ccosh`, `csinh` and `ctanh` the pair kernels beneath them
(`src/math/__math.h`). `ccos`, `csin` and `ctan` are `ccosh(iz)`, `−i csinh(iz)` and `−i ctanh(iz)`,
as Annex G.6 defines them, so their special values and signs are those three's at iz. `ccosh` and
`csinh` take e^|x|/2 for cosh x and sinh x from |x| = 22 (12 for `float`), squaring e^(|x|/2), so
a part overflows only where its value does — `ccosh(710 + i)` is finite, and `ccosh(1000 + i10^-300)`'s
imaginary part too. `ctanh` is (sinh x cosh x + i sin y cos y) / (sinh² x + cos² y), the
denominator a sum of squares with no cancellation, carried as pairs; from |x| = 22 (10 for `float`)
it is ±1 + i·4 sin y cos y e^−2|x|, a signed zero once that underflows, never NaN.

The inverse functions work in the first quadrant and give the parts the signs the symmetries ask
(`casinh` and `catanh` odd, all six conj-symmetric). `casinh` and `cacosh` share
`__yalibc_casin_k.c`: for z = a + ib, A = (|z + 1| + |z − 1|)/2, asin z = atan2(a, sqrt(A² − a²)) +
i acosh A, with A − a and A − 1 formed without cancellation (|z + 1| − (a + 1) = b²/(|z + 1| + a + 1),
and so on) and acosh A as `log1p`, so a tiny b keeps its bits where b² would underflow; from |z| =
2^27 sqrt(A² − a²) is b and acosh A is log 2|z| (`clog`'s real part plus log 2), no z² formed, so
nothing overflows. `catanh`'s real part
is log1p(4a/((1 − a)² + b²))/4, or (log|1 + z| − log|1 − z|)/2 where that denominator is below 1/4 —
z near 1, where b² would underflow — and its imaginary part atan2(2b, 1 − a² − b²)/2, the squares
summed as pairs below 2; from |z| = 2^27 it is iπ/2 + 1/z. A real or imaginary z where a real
function applies is that function (`asinh`, `atanh`, `acosh`, `asin`, `acos`, `atan`). `casin` and
`catan` are `−i casinh(iz)` and `−i catanh(iz)`, as G.6 defines them, and `cacos` is ∓i `cacosh`
(G.6.1.1's lines being what G.6.2.1's imply). Each `f` form computes in `double` and rounds each part
once to `float`. Every special value of Annex G.6 is given exactly, both signed zeros taken
apart on the branch cuts (the negative real axis for `clog`, `csqrt` and `cpow`: an imaginary part +0
gives the upper side, −0 the lower). Where G leaves a sign open yalibc chooses:

- `cexp(−∞ ± i∞)` is +0 ± i0 and `cexp(−∞ + iNaN)` is +0 + i0;
- `csqrt(−∞ + iNaN)` is NaN + i∞;
- `ccosh(±0 ± i∞)` and `ccosh(±0 + iNaN)` are NaN + i0, the zero's sign x's times y's (a NaN's
  counting as +), so `ccosh` stays even and conj-symmetric; `ccosh(±∞ ± i∞)` is +∞ + iNaN;
  `ccosh(NaN ± i0)` is NaN ± i0, y's sign;
- `csinh(±0 + i∞)`, `csinh(±0 + iNaN)`, `csinh(±∞ + i∞)` and `csinh(±∞ + iNaN)` have x itself
  as the real part;
- `ctanh(±∞ ± i∞)` is ±1 ± i0, the zero y's sign, and `ctanh(±∞ + iNaN)` is ±1 + i0. `ctanh(+0 + i∞)`
  and `ctanh(+0 + iNaN)` are +0 + iNaN, as C17 gives them (DR 471; C11 had NaN + iNaN);
- `ccos`, `csin` and `ctan` carry those choices through iz: `ccos(NaN + i0)` is NaN − i0, say;
- `cpow(x, y)` is `cexp(y clog x)`, as G.6.4.1 allows, so its special values are what those two
  imply: 0^0 is NaN + i0 (`cexp(0 · (−∞ + i0))`), x^0 is 1 ± i0 for a finite nonzero x. A real y
  (imaginary part ±0) multiplies each part of `clog x` alone, so no 0 · ∞ arises there; it equals
  the formula wherever the formula's product meets none. For a finite nonzero x and a finite y the
  formula is carried as pairs (`__yalibc_cpow_k.c`), so where a part of x^y is exactly 0 — (−4)^0.5's
  real part — it is 0: +0 for the cosine's part and Im(y log x)'s sign for the sine's, so
  conj x still gives conj(x^y);
- `cacosh(±0 + iNaN)` is NaN + iπ/2, what cacosh = ±i cacos and G.6.1.1's `cacos(±0 + iNaN)` =
  π/2 + iNaN imply (DR 471, the sign of π/2 left open; C11's G.6.2.1 had NaN + iNaN for every
  finite x), and `cacos(±∞ + iNaN)` is NaN − i∞
  whatever the NaN's sign;
- `casinh(NaN ± i∞)` is +∞ + iNaN, and `catanh(NaN ± i∞)` is +0 ± iπ/2;
- `casin` and `catan` carry those through iz: `casin(±∞ + iNaN)` is NaN − i∞ and `catan(±∞ + iNaN)`
  ±π/2 − i0. `catanh(±1 ± i0)` is ±∞ ± i0 through `log`'s pole, which raises divide-by-zero (the
  host runner does not observe the flags).

Accuracy is D11's: `cabs` and `carg` within 1 ulp (they are `hypot` and `atan2`), and `cexp`,
`clog`, `csqrt`, `cpow`, the six trigonometric and hyperbolic functions and their six inverses within 4 ulps per part where the part is at least 2^-26 (2^-12 for
`float`) of the result's modulus, and within 4 ulps of the modulus where it is smaller —
cancellation makes such a part's own relative error unbounded — save where the modulus overflows the
type, when a finite part is held to 4 ulps of its own. `cpow` holds it while |y log x| is
below 2^12: log x and y log x are carried as pairs to some 2^-66 (`__yalibc_log_dd`'s), an error that
|y log x| multiplies, so past that the bound grows with it — the result itself being that
sensitive to x's and y's last bits. `cpowf` is `cpow`'s pair computation rounded to `float`. The
oracle `tests/gen/complex.sysl` checks every function against a 320-bit reference
(`tests/README.md`). The inverses' worst errors over its vectors, per part in ulps:

| | `cacos` | `cacosh` | `casin` | `casinh` | `catan` | `catanh` |
|---|---|---|---|---|---|---|
| `double` | 1.49 | 1.49 | 1.42 | 1.25 | 1.33 | 0.89 |
| `float` | 0.50 | 0.50 | 0.50 | 0.50 | 0.50 | 0.50 |

A compiler with no complex types defines `__STDC_NO_COMPLEX__`, which lets an implementation leave
the header out (C11 §6.10.8.3): a build for it holds neither the header nor `src/complex/`'s
members. Its tests run on the host (`tests/complex/`, through `tests/run.sysl`).

## Configuration

`unistd.h` claims POSIX.1-2024 (`_POSIX_VERSION` and `_POSIX2_VERSION` 202405L) and not the XSI
option: XSI's least `PATH_MAX` is 1024 and yalibc's is 256, so `_XOPEN_VERSION` and the `_XOPEN_`
options are left out and `sysconf` answers -1 for them. Each option POSIX makes mandatory is 202405L
(or greater than zero where its page asks only that); an optional one is 202405L where its functions
work here — `_POSIX_ADVISORY_INFO`, `_POSIX_CPUTIME`, `_POSIX_FSYNC` and `_POSIX_SYNCHRONIZED_IO`
among them — and `_POSIX_ASYNC_IO` is 1; one whose functions can only fail here is 0, supported for
compilation, and `sysconf` answers -1 for it. `limits.h` holds the minimum-or-more values a small
system has: `PATH_MAX` 256, `NAME_MAX` 255, `NGROUPS_MAX` 8 (`sysconf`'s `_SC_STREAM_MAX` is `FOPEN_MAX`); there is no
`PTHREAD_THREADS_MAX` (indeterminate) and `sysconf` answers -1 for it; `TIMER_MAX` is 32. `sysconf`
answers `_SC_CLK_TCK` 100, `_SC_PAGESIZE` 256 and `_SC_NSIG` 40, and -1 with `EINVAL` for a name of no
variable. `pathconf` and `fpathconf` answer the same values for every file (`__yalibc_pathconf`'s
table), after `stat` or `fstat` finds it; `confstr`'s `_CS_PATH` is `/bin:/usr/bin`, the threads flags, the
environment and the width-restricted environments are empty strings, and a programming environment's
flags have no value (none is supported, `int` being narrower than ILP32's): 0, `errno` unchanged. The types of `sys/types.h` are re-homed under `__YALIBC_<TYPE>` guards in every header that
must declare one too (`intptr_t` among them, in `stdint.h` and `unistd.h`).

## Databases and loading

POSIX.1-2024's `dlfcn.h`, `ndbm.h`, `utmpx.h`, `pwd.h` and `grp.h` are declared whole and every
function links, each its own member; the core's answer is what a system of one program image, one
user and no database files gives.

| header | the core's functions |
| --- | --- |
| `dlfcn.h` | `dlopen` of a null file answers the running image's handle, the one there is, at any mode; of any file a null pointer (not found). `dlsym` answers a null pointer — the image keeps no symbol table — and `dlclose` 0 for the image's handle, which stays good, and -1 for any other. Each failure leaves `dlerror` a message (`object not found`, `symbol not found`, `invalid handle`), which it gives once and then a null pointer. `dladdr` answers 0 and leaves its `Dl_info_t` alone. `RTLD_LAZY` 1, `RTLD_NOW` 2, `RTLD_GLOBAL` 0x100, `RTLD_LOCAL` 0 |
| `ndbm.h` | `dbm_open` answers a null pointer with `ENOSYS`, so no `DBM` exists; `dbm_error` and `dbm_clearerr` answer 0, `dbm_store` and `dbm_delete` -1, `dbm_fetch`, `dbm_firstkey` and `dbm_nextkey` a `datum` of a null `dptr` and a `dsize` of 0, and `dbm_close` does nothing, `errno` left alone. `DBM` is an incomplete structure, a port's to define |
| `utmpx.h` | the database has no entry: `getutxent`, `getutxid` and `getutxline` answer a null pointer with `errno` as it was, `setutxent` and `endutxent` do nothing, `pututxline` answers a null pointer with `ENOSYS`. `struct utmpx` has `ut_user[32]`, `ut_id[4]`, `ut_line[32]`, `ut_pid`, `ut_type` and `ut_tv`, a `struct timeval` (defined here under the guard `__YALIBC_TIMEVAL`); the types of entry have Linux's values |
| `pwd.h`, `grp.h` | the user and group databases are empty: `getpwnam`, `getpwuid`, `getgrnam`, `getgrgid`, `getpwent` and `getgrent` answer a null pointer with `errno` as it was; the four `_r` forms answer 0 with `*result` null, whatever the buffer's size; `setpwent`, `endpwent`, `setgrent` and `endgrent` do nothing |

A port replaces a header's functions together (§ Porting).

## Locale objects

There is one locale, "C", which is the POSIX locale, and so one locale object. `locale.h` has
POSIX.1-2024's `LC_MESSAGES` (6, the last category — `setlocale` takes it, and takes the name
"POSIX" as it takes "C" and ""), the `LC_*_MASK` macros (each category's number as a bit;
`LC_ALL_MASK` 126), `locale_t` (a pointer to an opaque structure, defined under `__YALIBC_LOCALE_T`
in every header that must: `ctype.h`, `langinfo.h`, `libintl.h`, `locale.h`, `monetary.h`,
`string.h`, `strings.h`, `time.h`, `wchar.h`, `wctype.h`) and `LC_GLOBAL_LOCALE`.

| function | what it does |
|---|---|
| `newlocale` | the one locale object for "C", "POSIX" or "", whatever the mask and the base; a null `locale_t` and `ENOENT` for another name when the mask chooses a category, `EINVAL` for a mask with a bit that is no category's or a null name |
| `duplocale` | the locale object again, for an object or for `LC_GLOBAL_LOCALE`; it needs no memory |
| `freelocale` | nothing: the object has no resources, and stays usable |
| `uselocale` | keeps which of the object and `LC_GLOBAL_LOCALE` (at first) is the program's current locale and answers the one before; a null locale only asks; anything else is a null `locale_t` and `EINVAL`. No function reads the choice, both being "C" |
| `getlocalename_l` | "C" for every category (`LC_ALL` too) of the object or the global locale; a null pointer for a number that is no category |
| `nl_langinfo`, `nl_langinfo_l` | the POSIX locale's string for each of `langinfo.h`'s 79 items: `CODESET` "UTF-8", the formats `%c`, `%x`, `%X` and `%r` stand for, "AM", "PM", the day and month names and their three-letter abbreviations (written into one static array, which the next abbreviation overwrites), the alternative month names the same as the months', `RADIXCHAR` ".", `YESEXPR` "^[yY]", `NOEXPR` "^[nN]", and "" for the era items, `ALT_DIGITS`, `THOUSEP` and `CRNCYSTR` and for a number that is no item |
| the 14 `ctype.h` and 18 `wctype.h` functions ending `_l`, `strcoll_l`, `strxfrm_l`, `strerror_l`, `strcasecmp_l`, `strncasecmp_l`, `wcscoll_l`, `wcsxfrm_l`, `strftime_l`, `strfmon_l`, `gettext_l`, `dgettext_l`, `dcgettext_l`, `ngettext_l`, `dngettext_l`, `dcngettext_l` | the function without the `_l`, the locale object not read |
| `wcscasecmp_l`, `wcsncasecmp_l` | compare what `towlower` maps each character to, as unsigned values: the ASCII letters lose their case and nothing else does |

Each is its own member, and no member that existed refers to one. A port with more locales than
one replaces the family together — the locale object (`__yalibc_c_locale`), `setlocale`, the five
functions over the object, `nl_langinfo` and each `_l` function it wants to read the object.

## Polling

`poll.h` and `sys/select.h` over the system stubs, which have no way to ask whether input waits.
`ppoll` and `pselect` do the work; `poll` and `select` are those with the time converted and the
mask of blocked signals left alone.

- Every open descriptor is ready to read and to write, a file as POSIX has it and a terminal because
  nothing says otherwise, so a read from one may still block. `ppoll` gives each `revents` those of
  `POLLIN`, `POLLRDNORM`, `POLLOUT` and `POLLWRNORM` its `events` ask for, `POLLNVAL` for an fd that
  is not open and 0 for a negative one. `pselect` leaves the read and write sets as given, empties
  the error set below `nfds`, and answers the count of descriptors in the first two; a set naming a
  descriptor that is not open is EBADF, an `nfds` below 0 or above `FD_SETSIZE` (64) EINVAL.
- With nothing ready the call waits, and nothing can make a descriptor ready meanwhile: it answers 0
  once the timeout has passed on `CLOCK_MONOTONIC` — at once for a zero one, never for a null one or
  `poll`'s negative one — or -1 with EINTR once a signal's handler has run: `alarm`'s SIGALRM, sent
  here as in the waits of `signal.h`, or a signal the call's mask let through. A timeout that is no
  time is EINVAL, looked at only where the call must wait.
- `fd_set` is two `unsigned long`, 32 descriptors in each whatever the width of `long`.

## Terminals

`termios.h`, with `unistd.h`'s `ttyname`, `ttyname_r`, `tcgetpgrp` and `tcsetpgrp` and `stdio.h`'s
`ctermid`. The system stubs say whether a descriptor is a terminal (`isatty`) and nothing more, so:

- `cfgetispeed`, `cfgetospeed`, `cfsetispeed` and `cfsetospeed` read and write a `struct termios`
  and work; a speed that is none of `B0` to `B38400` is EINVAL.
- `tcgetattr`, `tcsetattr`, `tcdrain`, `tcflow`, `tcflush`, `tcsendbreak`, `tcgetwinsize`,
  `tcsetwinsize`, `ttyname` and `ttyname_r` fail each time: EBADF for an fd that is not open, ENOTTY
  for one that is no terminal, and for a terminal EINVAL where an action or selector is none of the
  header's, else ENOSYS.
- The process has no controlling terminal: `tcgetsid`, `tcgetpgrp` and `tcsetpgrp` fail with ENOTTY
  (EBADF for an fd that is not open), and `ctermid` gives the empty string, `L_ctermid` being 1.

A port with terminals supplies its own members (§ Porting).

## Time zone, getdate and timers

- The one zone is UTC whatever `TZ` says: `tzname[0]` and `tzname[1]` are "UTC", `timezone` and
  `daylight` 0, and `tzset` sets them so again. `struct tm` has POSIX.1-2024's `tm_gmtoff` and
  `tm_zone`: `gmtime`, `localtime`, their `_r` forms, `mktime`, `timegm`, `getdate` and `strptime`'s
  `%s` and `%Z` set them to 0 and to "UTC", a constant string of the library's own (not `tzname[0]`,
  so reading a time links nothing of `tzset`'s); `strftime`'s and `wcsftime`'s `%z` and `%Z` read them,
  so they write "+0000" and "UTC" for those and, for a structure a program set itself, its
  `tm_gmtoff` as `+hhmm` or `-hhmm` and its `tm_zone`'s string; each writes nothing where
  `tm_isdst` is negative, and `%Z` nothing for a null `tm_zone`.
- `getdate` reads its string by the first line of the file `DATEMSK` names that takes all of it, each
  line a `strptime` format, and fills in what the string leaves out from the time now as POSIX
  describes; `getdate_err` is 1 to 8 as POSIX numbers them.
- `clock_settime` fails: EINVAL for `CLOCK_MONOTONIC`, an unknown clock or a `tv_nsec` outside
  [0, 1e9), else EPERM. `clock_getcpuclockid` gives `CLOCK_PROCESS_CPUTIME_ID` for pid 0 or the
  process's own and answers ESRCH for any other. `CLOCK_THREAD_CPUTIME_ID` is named and read by
  nothing.
- The timers work, `TIMER_MAX` (32, `limits.h`) of them at once, on `CLOCK_REALTIME`,
  `CLOCK_MONOTONIC` and `CLOCK_PROCESS_CPUTIME_ID`, each function its own member and their table and
  wait one more (`src/time/__yalibc_timers.c`), which a program that makes no timer never links.
  `timer_settime` takes a relative or an absolute (`TIMER_ABSTIME`) time and a period; a time
  already passed expires at once. `SIGEV_SIGNAL` sends `sigev_signo` with `si_code` `SI_TIMER` and
  `sigev_value` (a null `sigevent` is `SIGALRM` with the timer's id); `SIGEV_NONE` only keeps time;
  `SIGEV_THREAD` is EAGAIN, as `pthread_create` is, the one thread being unable to start another.
  EINVAL answers an unknown clock, `sigev_notify` or signal, an id no timer has, a flag but
  `TIMER_ABSTIME`, and a time with a negative `tv_sec` or a `tv_nsec` outside [0, 1e9); EAGAIN a
  `TIMER_MAX` + 1st timer.
- No event arrives while a program computes, so a timer's expiry is told where `alarm`'s `SIGALRM`
  is sent, in the waits (`pause`, `sigsuspend`, `sigwait`, `sigwaitinfo`, `sigtimedwait`, and `poll`,
  `ppoll`, `select` and `pselect`; not `sleep` or `nanosleep`, § Porting): they wait for the first of
  alarm's time, each timer's expiry and their own deadline. The expiries a clock passed meanwhile
  are counted, and told with one signal, the rest being overruns; while a timer's signal is pending
  each expiry is an overrun too, and `timer_getoverrun` answers the count latched when the signal was
  delivered or accepted, at most `DELAYTIMER_MAX`. `timer_gettime` counts a passed expiry as passed.
  `CLOCK_REALTIME` reads whole seconds, so its timers expire when it reads their time, and the wait
  sleeps on `CLOCK_MONOTONIC` until the last second, which it waits on `CLOCK_REALTIME`. The
  obsolescent `getitimer` and `setitimer`, which POSIX.1-2024 removed, are not given.

## fenv.h

`fenv.h` (C17 §7.6) is the minimal one an implementation may give: its floating arithmetic rounds to
nearest and records no exception. yalibc does not do the arithmetic — a port's compiler and runtime
do (a soft float that rounds to nearest, ties to even, and has no flags, say) — so the header claims only
what yalibc's functions can keep:

- **Supported:** `FE_TONEAREST` (0), the one rounding direction; `fenv_t` and `fexcept_t`;
  `FE_DFL_ENV`, the environment a program starts in; `FE_ALL_EXCEPT`, 0; the 11 functions.
- **Not supported, so not defined:** `FE_DOWNWARD`, `FE_UPWARD`, `FE_TOWARDZERO`, and every
  exception macro — §7.6p6 defines `FE_DIVBYZERO`, `FE_INEXACT`, `FE_INVALID`, `FE_OVERFLOW` and
  `FE_UNDERFLOW` each only where the functions support it, so `#if defined(FE_INEXACT)` answers.
- **The answers** are what §7.6.2–7.6.4 require of such an implementation: `feclearexcept`,
  `feraiseexcept`, `fesetexceptflag` and `fegetexceptflag` succeed (0) for an argument of 0 and
  refuse (1) any other, which names no supported exception, `fegetexceptflag` storing nothing when
  it refuses; `fetestexcept` answers 0; `fegetround` answers `FE_TONEAREST` and `fesetround`
  establishes it alone (0), refusing every other value (1); `fegetenv`, `feholdexcept` (non-stop
  mode is the only mode), `fesetenv` and `feupdateenv` succeed. `FLT_ROUNDS` stays 1 and
  `math_errhandling` `MATH_ERRNO`.
- **`#pragma STDC FENV_ACCESS`** is the compiler's to read; with one mode and no flags it changes
  nothing.

Rounding modes and the five flags need the arithmetic itself to keep them (a runtime's soft float or
the processor's, with the compiler honouring `FENV_ACCESS`), which is outside the library; this is
the header that is true of yalibc's functions on every target. One portable member per function, in `src/fenv/`, and `__yalibc_fe_dfl_env`, the
object `FE_DFL_ENV` points at. On the host runner (`tests/fenvhost/`) the programs use this header
and these members, which say nothing about the host FPU's real state — they describe yalibc, not the
host.

## stdatomic.h

`stdatomic.h` (C17 §7.17) is written for a compiler that has atomic types and clang's `__c11_atomic_*`
builtins: each generic function is a macro over its builtin, which takes an `_Atomic` object of any
type — integer, pointer, float or struct — steps an atomic pointer by elements (DR 486), and compares
by representation (DR 431), so a compare-exchange on a struct or a float tells −0 from +0 and
matches a NaN with the same bits. `memory_order`'s six values are the builtins' 0–5. The 37 atomic
types are `_Atomic` of the types written in from the target, as `stdint.h`'s are, so the header
declares none of `stddef.h`'s, `stdint.h`'s or `uchar.h`'s names. Every `ATOMIC_*_LOCK_FREE` is `2`, a
plain number `#if` reads (DR 458): every atomic integer and pointer type is always lock-free, and
`atomic_is_lock_free` answers true of each. `ATOMIC_VAR_INIT` is kept, obsolescent (DR 485), and
`kill_dependency(y)` is `(y)`.

The fences and the four `atomic_flag` operations are functions (§7.1.4p1), `src/stdatomic/`'s
members, beside macros doing the same in place. Each `atomic_flag` operation, and each fence not
`memory_order_relaxed`, is sequentially consistent whatever order it is given — never weaker than asked,
and so `atomic_flag_clear_explicit` takes `memory_order_consume`, which §7.17.8.2 allows and a store does
not.

A compiler with no atomic types defines `__STDC_NO_ATOMICS__`, which lets an implementation leave
the header out (C17 §6.10.8.3): a build for it holds neither the header nor `src/stdatomic/`'s
members. Its tests run on the host, one thread (`tests/stdatomic/`).

## tgmath.h

`tgmath.h` (C17 §7.25) includes `math.h` and `complex.h` and defines the 60 type-generic macros: the
17 with a real and a complex function (`acos` … `tanh`, `exp`, `log`, `pow`, `sqrt`, `fabs`), the 38
with a real function alone (`atan2` … `trunc`; `modf` has none, §7.25p5) and the five with a complex
function alone (`carg`, `cimag`, `conj`, `cproj`, `creal`). It adds no member to the library: each
macro is a generic selection (§6.5.1.1) naming functions `math.h` and `complex.h` declare, and
nothing of a compiler's own — no builtin, no `typeof`, no overloading — so any C11 compiler takes it.

- **One generic argument**: `_Generic((x), float: sinf, long double: sinl, float _Complex: csinf,
  double _Complex: csin, long double _Complex: csinl, default: sin)(x)`. Whatever is not one of the
  five named types is `double`'s — every integer type (§7.25p3) and `double` itself.
- **Two or three**: the selection is on a sum of one zero per generic argument, each of that
  argument's type if it is a floating type and a `double` zero otherwise (itself a selection). The
  usual arithmetic conversions give the sum the type §7.25p3 determines: `long double` if any
  argument is, else `double` if any is `double` or an integer, else `float`; complex of that type if
  any argument is complex. So `pow(2, 3.0f)` is `pow`, `fma(f, f, 1.0L)` is `fmal`, and
  `pow(f, z)` with a `double complex` z is `cpow`.
- **Arguments that are not generic** choose nothing, whatever is written there: `frexp`'s and
  `remquo`'s pointer, `ldexp`'s and `scalbn`'s `int`, `scalbln`'s `long`, `nexttoward`'s
  `long double`.
- **Each argument is evaluated exactly once**: a selection's controlling expression is not evaluated
  (§6.5.1.1p3), and the chosen function is then called with the arguments as written.
- **A macro's name with no `(` after it is the function** (`double (*f)(double) = sqrt;`,
  `(sqrt)(x)`), as for any function-like macro.
- The five complex-only macros choose a complex function for a real argument too: `creal(2.0f)` is
  `crealf`'s `float`, `conj(2)` is `conj`'s `double complex`.

A compiler that defines `__STDC_NO_COMPLEX__` gets `math.h` alone and selections with the three real
arms alone; the five complex-only macros are not defined and no name of `complex.h`'s is taken.
`tests/tgmath/` holds for such a compiler at both widths of `int`
and of `double` (with a binary32 `double`, `double` and `long double` are still types of their own,
so the choice is the same). The host runner runs the same programs with `complex.h` and with
`__STDC_NO_COMPLEX__` defined, and the complex choices (`tests/tgmathhost/`).

What the tests cannot see: `lrint`, `lround`, `llrint`, `llround` and `ilogb` return one type whatever
they are given, and an f function's value there is the double function's of the same float, so for
them only the integer-is-double rule shows (2^24 + 1 survives). Where `long double` has `double`'s
format, an l function is told from the double one by its type alone.

## Porting

A port is a directory its consumer keeps in the consumer's own repository; yalibc holds none. It
has `include/`, the headers below; `src/`, with `__port.h`, the stubs and the members that take the
core's place; the header templates' values; and the port's own tests. A build reads yalibc's layout
and `src/manifest` (§ The manifest) over it. A port supplies, as newlib's syscall layer does:

1. **`__port.h`**, the one header of the port's the core includes: the system stubs' declarations and
   `_open`'s `O_` flags, `__YALIBC_CONFIG_STREAM_BUFFER` and `__YALIBC_CONFIG_SINK_BUFFER`, the bytes
   of the streams' buffers and of printf's sink, and `__YALIBC_CYCLES_PER_SECOND`, what `_clock` counts
   in a second. It may define `__YALIBC_MACHINE`, the string `uname` gives as the machine (at most 15
   characters); without it the machine is empty.
2. **The system stubs** `_read`, `_write`, `_open`, `_close`, `_lseek`, `_isatty`, `_unlink`, `_rename`,
   `_time`, `_clock`, `_exit`, `_abort` and `_sbrk`: a failing one answers −1 with `errno` set
   (`_isatty` answers 0; `_time` and `_clock`, which answer 64-bit values, all ones). The stream
   core calls `_write`, `_read`, `_lseek` and `_close` through pointers set to them statically, which
   the memory streams replace; `__port.h`'s `__YALIBC_SYS_INT` and `__YALIBC_SYS_UINT` name the stubs'
   word types for those pointers. `_exit` takes an `int`, as POSIX's `unistd.h` declares it: it is
   that function itself, and `unistd.h`'s `read`, `write`, `close`, `lseek`, `isatty` and `unlink`
   and `fcntl.h`'s `open` and `creat` are the core's C over the others, as `time.h`'s clocks are over
   `_time` (`CLOCK_REALTIME`, whole seconds) and `_clock` (`CLOCK_MONOTONIC` and
   `CLOCK_PROCESS_CPUTIME_ID`, the cycles over `__YALIBC_CYCLES_PER_SECOND`, which is from 2 to
   18,446,744,073 so that the nanoseconds are exact, as `clock`'s ticks then are at any such rate, one
   under `CLOCKS_PER_SEC` or no multiple of it among them).
3. **`errno.h`**: `errno`, which the stubs store into, and the `E` numbers, `EBADF`, `EDOM`, `EINVAL`,
   `EMFILE`, `ENOMEM`, `ERANGE` and `ESPIPE` among them: every name POSIX.1-2024's `<errno.h>` defines,
   with Linux's numbers (EWOULDBLOCK is EAGAIN's, ENOTSUP EOPNOTSUPP's), and `strerror` has a message
   for each; and **`fcntl.h`**, with the `O_` flags `_open` takes — exactly those it has a bit for,
   spelled as `__port.h`'s headers spell them — `mode_t`, `off_t` and `open` and `creat`.
4. **`setjmp.h`, `setjmp` and `longjmp`**, which have no portable C form, and with them
   **`sigjmp_buf` and `sigsetjmp`**: `setjmp.h` defines `sigset_t` as `signal.h` does (under the
   guard `__YALIBC_SIGSET_T`), a `sigjmp_buf` that is an array of one structure with the members
   `jmp_buf __jmp` first, `int __saved` and `sigset_t __mask`, and declares `sigsetjmp` and
   `siglongjmp`; `sigsetjmp` saves into `__jmp` what `setjmp` saves and then jumps, its arguments
   and return address as they came, to the core's `__yalibc_sigsetjmp` (Signals, below).
5. **The header templates' values** and the configuration header.

The core takes `long double` to have `double`'s format (`float.h`'s `LDBL_` values are its `DBL_`
ones), so a port writes none of the functions that are another under a second name: each is a member
of the core's, one a name, that calls the function it equals, and a program links only those it
calls. Nothing of this is taken silently: where the compiler's `long double` has not `double`'s
significand and exponent range, each of those members fails to compile, with a static assertion
naming the cure. **A port whose `long double` is wider supplies its own member for every `long
double` name it builds** — `math.h`'s `l` functions, `nexttoward` and `nexttowardf`, `complex.h`'s
`l` functions, `strtold` and `wcstold` — and the core's of that name is then never compiled. **The
core does not yet convert a wider `long double`** in `printf`'s and `scanf`'s `L` conversions
(`__yalibc_format_float`, `__yalibc_scan_float`) nor classify one (`fpclassify` and the macros made
of it, through `__yalibc_fpclassify`): those three stop the build with an assertion saying so, and
supplying a member does not answer it. `float.h`'s `LDBL_` values are the compiler's own and need
nothing.

A port **may** supply its own member of the same name as one of these, which then takes the core's
place:

- **The second names**: the `long double` forms of `math.h`'s functions (`sinl` is `sin`, and so each
  of the 56), `strtold` and `wcstold` (`strtod`, `wcstod`), `nearbyint`, `nearbyintf` and `nearbyintl`
  (`rint`, `rintf`, `rint`: there is no floating-point environment), `ldexp`, `ldexpf` and `ldexpl`
  (`scalbn`, `scalbnf`, `scalbn`: `FLT_RADIX` is 2) and `nexttoward` and `nexttowardl` (`nextafter`).
  The core's is a call; a port whose assembler can give one function two names supplies the name as
  an alias and saves the call. Where `double` is binary32 the core's still serve, each calling the
  `double` name the port gave to the float function.
- **`__yalibc_float_hook`**: the core's refers to the floating formatter, so any program using printf
  links it; with weak imports, and a compiler that imports `__yalibc_format_float` into a unit that may
  print a floating value, a program printing only integers links none of it.
- **`__yalibc_scan_hook`**: the same for the scanf family's floating conversions, `__yalibc_scan_float`,
  which a compiler imports into a unit that may read a floating value; **`__yalibc_wscan_hook`** for the
  wscanf family's, `__yalibc_wscan_float`.
- **`__yalibc_wide_hook`** and **`__yalibc_scan_wide_hook`**: the same for the printf family's `%lc` and
  `%ls` (`__yalibc_format_wide`) and the scanf family's `%lc`, `%ls` and `%l[` (`__yalibc_scan_wide`).
- **`__yalibc_wait_until`**, the wait `clock_nanosleep`, `nanosleep` and `sleep` make:
  `int __yalibc_wait_until(clockid_t clock_id, const struct timespec *until)` returns once `clock_id`,
  `CLOCK_REALTIME` or `CLOCK_MONOTONIC`, reads `*until` or later (an absolute time, `tv_sec` 0 or
  more, `tv_nsec` within [0, 1e9); a relative request arrives as the clock's reading plus the
  interval), answering 0, or an error number, which `clock_nanosleep` answers (EINVAL where the clock
  cannot be read). The core's reads `_time` or `_clock` until then, costing the processor the whole
  wait; a port's may be a sleep of its system's or a low-power wait. A program may define its own
  too.
- **Signals** (`signal.h` with POSIX.1-2024's 27 signals and eight realtime ones, `sigaction`, the
  mask, the waits, `kill` and its kin, `alarm`, `pause`, the names) have no hook: no system source of
  signals exists, so their state is the core's (`src/signal/__signal.h`; `raise` reaches POSIX's
  half through a pointer, so a program of `raise` and `signal` links none of it). `alarm`'s
  `SIGALRM` and the timers' signals are sent only where the library waits (`pause`, `sigsuspend`,
  `sigwait`, `sigwaitinfo`, `sigtimedwait`, and `ppoll` and `pselect` through
  `__yalibc_poll_wait`), which sleeps through `__yalibc_wait_until`; the timers need no hook of
  their own. **`sigsetjmp`** is the port's, beside `setjmp`: it fills the `jmp_buf` at the head
  of the `sigjmp_buf` its `setjmp.h` defines and jumps to the core's
  `int __yalibc_sigsetjmp(sigjmp_buf env, int savemask)`, which keeps the mask; `siglongjmp` is the
  core's, over `longjmp`. `sigaltstack` fails with ENOSYS until a port supplies it. A port with
  processes replaces **together** `getpid` (1 here), `kill`, `killpg` and `sigqueue`, with the other
  process-id functions.
- **The process and who it is** have no hook: each function is its own member, answering what is true
  of one process with no parent, of user and group 0 without privileges, and a port with more
  replaces it by name. The functions of a family share what they say, so a port replaces a family
  **together**:

  | family | here |
  |---|---|
  | `getpid`, `getppid`, `getpgrp`, `getpgid`, `getsid`, `setpgid`, `setsid` (with `kill`, `killpg`, `sigqueue`) | process 1, parent 0, leader of group and session 1; `setsid` EPERM, and `setpgid` of the process EPERM, as for a session leader. `getpgrp`, `getpgid`, `getsid`, `setpgid`, `getpriority` and `setpriority` call `getpid` for the process's own id, so a port's `getpid` alone moves them |
  | `getuid`, `geteuid`, `getgid`, `getegid`, `getresuid`, `getresgid`, `setuid`, `seteuid`, `setgid`, `setegid`, `setreuid`, `setregid`, `setresuid`, `setresgid`, `getgroups` | every id 0 and no supplementary group; setting an id to 0 (or −1, "as it is", where the call takes it) is 0, to another EPERM |
  | `fork`, `_Fork`, `execl`, `execle`, `execlp`, `execv`, `execve`, `execvp`, `fexecve`, `wait`, `waitpid`, `waitid`, `popen`, `pclose`, `system` | `fork`, `_Fork` and `popen` EAGAIN, `system` of a command −1 with EAGAIN, the exec functions (through `__yalibc_exec`, `src/unistd/__exec.h`) ENOENT for a file that is not there or an empty path, EACCES for a directory and ENOEXEC for a file that is there, `fexecve` EBADF for a descriptor that is not open; the `p` forms search no directory, the file being the path; the waits and `pclose` ECHILD |
  | `nice`, `getpriority`, `setpriority` | one nice value, `__yalibc_nice` (`src/unistd/__nice.h`), from 0 up to `NZERO` − 1; lowering it is EPERM (`nice`) or EACCES (`setpriority`) |
  | `getrlimit`, `setrlimit` | no limit: `RLIM_INFINITY`; setting a lower one ENOSYS |
  | `getrusage`, `times` | the processor time of `CLOCK_PROCESS_CPUTIME_ID` (through `__yalibc_clock`), in microseconds and in 100ths of a second; system and children's times 0 |
  | `gethostname`, `uname` (`nodename`), `gethostid` | "localhost", id 0; `uname`'s system is "yalibc", its release and version empty, its machine `__YALIBC_MACHINE` |
  | `getlogin`, `getlogin_r` | no controlling terminal: ENXIO |

- **Terminals, polling and setting the time** have no hook; a port replaces the functions by name, each family
  together. *Terminals*: `tcgetattr`, `tcsetattr`, `tcdrain`, `tcflow`, `tcflush`, `tcsendbreak`,
  `tcgetwinsize`, `tcsetwinsize`, `tcgetsid`, `tcgetpgrp`, `tcsetpgrp`, `ttyname`, `ttyname_r` and
  `ctermid` — the core's fail (ENOTTY for a file, ENOSYS for a terminal, the empty path), there being
  nothing to reach a terminal's modes through; `cfgetispeed`, `cfgetospeed`, `cfsetispeed` and
  `cfsetospeed` only read and write `struct termios` and stay. *Polling*: the core's `ppoll` and
  `pselect` (`poll` and `select` call them) report every open descriptor ready, a terminal too, and
  wait through `__yalibc_poll_wait` only for their timeout or a signal's handler; a port that can
  ask whether input waits supplies its own `ppoll` and `pselect`. *Time*: `clock_settime` (EPERM)
  alone; the timers are the core's, over the clocks and `__yalibc_wait_until`. The one zone is UTC:
  `tzset` and its variables say so, and `getdate` fills in from that time.
- **Spawning** (`spawn.h`): the attributes and the file actions are the core's objects, laid out in
  the header — `posix_spawnattr_t`'s six members, and `posix_spawn_file_actions_t`'s list of `struct
  __yalibc_spawn_action` in the order added, each with its path's copy. A port with processes
  replaces **together** `posix_spawn` and `posix_spawnp` (EAGAIN here) with `fork`, the `exec`
  functions and the waits, and reads the two objects as they are. `struct sched_param` is under
  `__YALIBC_STRUCT_SCHED_PARAM`, which `sched.h` shares.
- **Families that fail until a port has what they need**, each replaced by name: `getentropy` (ENOSYS:
  no source of entropy); `posix_openpt` (ENOSYS) **together** with `grantpt`, `unlockpt` (EINVAL),
  `ptsname` and `ptsname_r` (ENOTTY) — each of the four EBADF first for a descriptor that is not
  open, and `ptsname_r` EINVAL for a null name; `crypt`, `encrypt` and `setkey` (ENOSYS) **together**.
- **`__yalibc_fstat`**, the status `fstat`, `stat` and `lstat` give: `int __yalibc_fstat(int fd, struct
  stat *st)` writes `*st` with the status of the file open at `fd` and answers 0, or answers an error
  number (EBADF for an fd that is not open) with `*st` untouched; it may change `errno`, which `fstat`
  restores on success and sets to the error number on failure. The core's learns what `_isatty` and
  `_lseek` can say — a terminal is a character device, an fd that cannot seek a pipe, any other a
  regular file whose size is the offset of its end, the offset set back where it was — and gives
  fixed values for what they cannot (times 0, `st_nlink` 1, ids 0, mode 0644 for a file); a port
  whose system keeps its files' status supplies its own. A program may define its own too.
- **The rest of the descriptor functions** (POSIX.1-2024). The core's are C over the stubs above and need no more of a port: `pread`,
  `pwrite`, `readv`, `writev` (`sys/uio.h`), `posix_close`, `posix_fallocate`, `openat`, `dprintf`,
  `vdprintf`, `fseeko`, `ftello`; `umask`, whose mask the library keeps (`__yalibc_umask`) and `open`,
  `openat` and `creat` take off a new file's mode; and `open`'s flags past the stub's, which it
  serves itself (`O_DIRECTORY` failing with ENOTDIR). Those with nothing to do where one process
  has every file to itself answer 0: `fsync`, `fdatasync`, `sync`, `lockf`, `posix_fadvise`, and
  `fcntl`'s lock and owner commands. Those the stubs cannot serve fail with ENOSYS after their own
  checks: `dup`, `dup2` (but for a descriptor onto itself), `dup3`, `pipe`, `pipe2`, `ftruncate`,
  `truncate`, and `fcntl`'s `F_DUPFD`, `F_GETFD`, `F_SETFD`, `F_GETFL` and `F_SETFL` commands. A port
  whose system has descriptor flags, duplication, pipes or truncation replaces these by name, and
  replaces together what shares state: {`dup`, `dup2`, `dup3`, `fcntl`, `pipe`, `pipe2`, and `open`
  with `openat` where `O_CLOEXEC` and `O_NONBLOCK` are to mean something}; {`ftruncate`, `truncate`};
  {`fsync`, `fdatasync`, `sync`}; {`lockf` with `fcntl`'s lock commands}. `__yalibc_fd_open(fd)`, 0
  or -1 with EBADF, is how the core's ask whether a descriptor is open (of `_isatty`).
- **The sockets**, a family a port replaces together, by name: `sys/socket.h`'s `socket`,
  `socketpair`, `accept`, `accept4`, `bind`, `connect`, `getpeername`, `getsockname`, `getsockopt`,
  `setsockopt`, `listen`, `recv`, `recvfrom`, `recvmsg`, `send`, `sendmsg`, `sendto`, `shutdown` and
  `sockatmark` (with `read`, `write` and `close`, which must serve a socket's descriptor too). The
  core has no network: `socket` and `socketpair` answer EAFNOSUPPORT and the rest find no socket
  (EBADF or ENOTSOCK through `__yalibc_notsock`; `sockatmark` ENOTTY). A port with a name service or
  with interfaces replaces `getaddrinfo` and `getnameinfo` (the core's translate numeric hosts and
  ports alone, and `freeaddrinfo` frees what the core's `getaddrinfo` allocates, so the two go
  together), the four databases of `netdb.h` (each empty in the core: `get…ent`, `get…by…`,
  `set…ent`, `end…ent` of hosts, networks, protocols and services, a database's functions together)
  and `net/if.h`'s `if_nameindex`, `if_freenameindex`, `if_nametoindex` and `if_indextoname`
  (together; the core has no interface).
- **The inner loops** `__yalibc_halve12`, `__yalibc_quadruple` (printf's) and `__yalibc_big_mul10`,
  `__yalibc_big_mul125`, `__yalibc_big_sub`, `__yalibc_big_half` (strtod's), over the structs of
  `src/internal/__fp.h`, which a port may write in its target's assembly.

A port whose system loads objects or keeps the databases supplies the functions themselves, a
**family** together, since each family shares its state (§ Databases and loading):

| family | what its members share |
| --- | --- |
| `dlopen`, `dlsym`, `dlclose`, `dlerror`, `dladdr`, `__yalibc_dlerr` | the handles, and the message `dlerror` gives (`const char *__yalibc_dlerr`, whose address is the core's one handle) |
| `dbm_open`, `dbm_close`, `dbm_error`, `dbm_clearerr`, `dbm_delete`, `dbm_store`, `dbm_fetch`, `dbm_firstkey`, `dbm_nextkey` | `DBM`, which the port defines (`struct __yalibc_dbm`) |
| `getutxent`, `getutxid`, `getutxline`, `pututxline`, `setutxent`, `endutxent` | the database's position and the entry answered |
| `getpwnam`, `getpwuid`, `getpwnam_r`, `getpwuid_r`, `getpwent`, `setpwent`, `endpwent` | the user database's position and the entry answered |
| `getgrnam`, `getgrgid`, `getgrnam_r`, `getgrgid_r`, `getgrent`, `setgrent`, `endgrent` | the group database's position and the entry answered |

**Paths and file status** have no hook: each function is its own member, and a port whose system
serves one supplies a member of the same name. Over the stubs the core's `access` and `faccessat`
open and close the file (no file is executable: X_OK of one is EACCES; a directory, which `_open`
answers EISDIR for, is there and can be read and searched); `readlink` and `readlinkat` fail with
EINVAL for a file that is there, none being a symbolic link; `mkstemp` and `mkostemp` open
`O_CREAT | O_EXCL` under a count written over the template's `XXXXXX`; `realpath` makes the path
plain from the name alone and asks `stat` whether it is there; and `faccessat`, `fstatat`,
`readlinkat`, `renameat` and `unlinkat` are the function without a descriptor for `AT_FDCWD` or an
absolute path, and EBADF or ENOTDIR for a relative path at any other descriptor, none being a
directory (`__yalibc_atpath`, the rule they share). The rest fail with ENOSYS (`getcwd` and `mkdtemp`
with a null pointer). The families a port replaces together, for the state or the system they share:

| family | the core's answer |
|---|---|
| `chdir`, `fchdir`, `getcwd`, with `realpath` of a relative name through `getcwd` | ENOSYS |
| `link`, `linkat`, `symlink`, `symlinkat`, with `readlink`, `readlinkat` | ENOSYS; `readlink` EINVAL or `lstat`'s error |
| `mkdir`, `mkdirat`, `rmdir` (which `unlinkat` with `AT_REMOVEDIR` calls), `mkdtemp` | ENOSYS |
| `mkfifo`, `mkfifoat`, `mknod`, `mknodat` | ENOSYS |
| `chmod`, `fchmod`, `fchmodat`, `chown`, `fchown`, `lchown`, `fchownat` | ENOSYS |
| `utimensat`, `futimens`, `utimes` | ENOSYS |
| `statvfs`, `fstatvfs` | ENOSYS |
| `__yalibc_atpath`, where a descriptor can be a directory | EBADF, ENOTDIR |

**Directories and patterns** (`dirent.h`, `glob.h`, `ftw.h`, `wordexp.h`) reach a port through one
function, **`posix_getdents`**: `ssize_t posix_getdents(int fildes, void *buf, size_t nbyte, int
flags)` writes the next entries of the directory open at `fildes` as `struct posix_dent`, as many as
`nbyte` bytes hold, and answers the bytes written, 0 at the directory's end, or -1 with `errno` set;
after `lseek(fildes, 0, SEEK_SET)` it starts again from the first entry. The core's answers that no
descriptor is a directory's (ENOTDIR, or EBADF for one that is not open), the stubs opening none. A
port whose system has directories supplies its own member of that name, an `open` that takes
`O_DIRECTORY`, and a `__yalibc_fstat`, `stat` and `lstat` that say which file is a directory; the
rest is the core's C over those: the directory streams (`opendir`, `fdopendir`, `readdir`,
`readdir_r`, `rewinddir`, `seekdir`, `telldir`, `dirfd`, `closedir`, `scandir`, `alphasort`), `glob`
and `globfree`, `nftw` (with `chdir`, `fchdir` and `getcwd` for `FTW_CHDIR`) and `wordexp`'s path
names. Over the core's own, `opendir` and `scandir` fail, `glob` finds a name without a pattern
character by its status and matches nothing with one, and `nftw` reports a directory `FTW_DNR`.
`wordexp` runs no shell and links none: it does quoting, the tilde, the parameter expansions over the
environment, field splitting and path names itself, and fails with `WRDE_CMDSUB` for a command
substitution or an arithmetic expansion, whether or not `WRDE_NOCMD` is set.

**Memory, interprocess communication and asynchronous I/O** (`sys/mman.h`, `sys/ipc.h`, `sys/shm.h`,
`sys/sem.h`, `sys/msg.h`, `mqueue.h`, `aio.h`, `devctl.h`; `src/sys/`, `src/mqueue/`, `src/aio/`,
`src/devctl/`) ask nothing new of a port: the core is written for one process in one address space,
over the heap, `fstat`, `stat`, `pread`, `pwrite` and the core's signals. `mmap` gives anonymous
memory that can be read and written — whole pages of `sysconf(_SC_PAGESIZE)` bytes, zeroed, from the
heap, `MAP_PRIVATE` or `MAP_SHARED` alike, since one process that never forks cannot tell them apart
— and refuses the rest (ENOTSUP for `MAP_FIXED` and for a protection it cannot honour; ENODEV for an
open file). The protections `mmap` and `mprotect` take are `PROT_READ | PROT_WRITE` and `PROT_WRITE`
alone, which allows reading too; `PROT_READ` alone and `PROT_NONE`, which POSIX also asks an
implementation to support, are ENOTSUP with every other, there being no memory protection to stop
the write or the access they forbid — a port with one replaces the family. `munmap` gives a whole
mapping back, `mprotect` and `msync` answer for pages of one mapping, and the lock and advice functions succeed, memory never
being paged. The `aio` functions do the operation before they return, as `pread`, `pwrite` and
`fsync` do it, leave its statuses for `aio_error` and `aio_return`, and tell its end as
`aio_sigevent` asks: `SIGEV_SIGNAL`'s signal is sent as the process's own, with `si_code`
`SI_ASYNCIO` and the value, which a signal queued where it is blocked keeps until it is delivered; `SIGEV_THREAD` is EAGAIN. `ftok` makes its key from
`stat`. The families a port with the facility replaces together:

| family | the core's answer |
|---|---|
| `shm_open`, `shm_unlink` | ENOSYS |
| `mq_open`, `mq_unlink` and the eight functions on a queue descriptor | ENOSYS; EBADF for a descriptor |
| `sem_open`, `sem_unlink`, `sem_close` | ENOSYS; EINVAL for `sem_close`, no semaphore being one `sem_open` opened |
| `shmget`, `shmat`, `shmctl`, `shmdt` | ENOSYS; EINVAL for an identifier or an address |
| `semget`, `semctl`, `semop` | ENOSYS; EINVAL for an identifier |
| `msgget`, `msgctl`, `msgsnd`, `msgrcv` | ENOSYS; EINVAL for an identifier |
| `posix_devctl` | ENOSYS, as its return value |
| `mmap` with its mappings (`src/sys/__mman.h`), where files or shared memory can be mapped | as above |

`src/stdio/__format.c`, `__yalibc_scan.c` and `__yalibc_scan_float.c` and `src/time/strftime.c` are each
**built twice**: as they stand, the narrow functions, and with `__YALIBC_WIDE_BUILD` defined, the wide
ones (`__yalibc_wformat`, `__yalibc_wscan`, `__yalibc_wscan_float`, `wcsftime`), each a member of its own
(`src/manifest`'s `twice` lines). The
`portable` build is the library with none of the optional ones — the core's own C in their place — and
printf's and strtod's hardest programs, and the port's inner loops, name it in a `.build` file and are
held to the same output over it (`tests/README.md`).

**A consumer runs `tests/` and its port's own tests** with a runner of its own (`tests/README.md`
gives the format): it compiles each program under its own name with `tests/` on the include path,
links it against yalibc, runs it at each configuration its toolchain builds — in a root directory of
its own where the test gives files — and compares what it writes on stdout and stderr, the status it
exits with and the files it leaves against the files beside it. The expectations of the sweeps and
vectors are computed by the oracles in `tests/gen/` and committed, so a port needs no sysl to run
them. The configurations are the target's: `int` 16 or 32 bits, `double` binary64 or binary32, plain
`char` signed or not, and the `portable` and `math-small` builds where a test asks for them. Which
members a program links, and that each function is a member of its own, the programs of
`tests/link/` state (`tests/README.md`'s `.links`). What a port's toolchain alone can see — sizes,
the library's text, what the compiler emits — stays in the port's suite.

yalibc's own runner, `tests/run.sysl`, builds over `tests/host/port/` with the toolchain whose words
are in `tests/host/toolchain`, and leaves out the programs `tests/host/skip` lists;
`YALIBC_TEST_PORT`, `YALIBC_TEST_TOOLCHAIN` and `YALIBC_TEST_SKIP` name another port directory,
toolchain file and skip list, for a port whose programs run on the host. It covers
the host's one configuration — `int` 32 bits, `double` binary64, the host's plain `char` — and the
others are a consumer's runner's to exercise.

## The manifest

A build finds the library's files from the layout: every `.c` directly under a directory of `src/`
is a member named by its file, every `.h` under `src/` an internal header, a file of a port's `src/`
with a member's name takes that member's place, and a header under `include/` holding an `@NAME@` is
a template. `src/manifest` says the rest, a kind and its words a line: the sources built a second
time as another member with a macro defined (`twice`), the directories built only by a compiler that
does not define a macro (`unless`), the small math tier's directory and the members only the exact
tier reaches (`tier`, `exact`), and the members built only where `double` is binary64 (`binary64`).

The text and message headers ask nothing new of a port. `iconv.h`, `libintl.h`, `nl_types.h` and
`monetary.h` are portable C over the heap alone: `iconv` converts between UTF-8, ASCII, ISO-8859-1
and UTF-16 and UTF-32 of either byte order; the gettext functions (`gettext_l` and
its five fellows of a locale object too) answer the message they were given and the `cat` functions
fail (ENOSYS, EBADF), there being no catalogs; `strfmon` and `strfmon_l` format for the "C" locale. `fmtmsg` and `syslog` reach the port through `write` on descriptor 2 only — `fmtmsg`
for `MM_PRINT`, `syslog` where `openlog` gave `LOG_CONS` — and a port with a console or a logger of
its own supplies its own member in place of the core's, as for any other.

## Provenance

yalibc is original work but for the files below, which are adapted from
[PDCLib](https://github.com/DevSolar/pdclib), the Public Domain C Library by Martin Baute and
contributors, released under [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (its
`COPYING.CC0`), at commit `38b588d2f97ca5346ebebfd01f05f318ef116692` (PDCLib has no tags). CC0 asks
for no credit; each file gives it anyway, naming the upstream file and the commit. Nothing was taken
from PDCLib's third-party parts (dlmalloc, the IANA tzcode). Each adapted function was checked against
C99 and fitted to yalibc's conventions; where the upstream code was wrong for C99 or a poor fit for a
target with a 16-bit `int` and little memory, yalibc's is its own.

| yalibc file | from PDCLib |
| --- | --- |
| `src/string/memchr.c` | `functions/string/memchr.c` |
| `src/string/strncat.c` | `functions/string/strncat.c` |
| `src/string/strspn.c` | `functions/string/strspn.c` |
| `src/string/strcspn.c` | `functions/string/strcspn.c` |
| `src/string/strpbrk.c` | `functions/string/strpbrk.c` |
| `src/string/strcoll.c` | `functions/string/strcoll.c` |
| `src/string/strxfrm.c` | `functions/string/strxfrm.c` |
| `src/stdlib/div.c` | `functions/stdlib/div.c` |
| `src/stdlib/atexit.c` | `functions/stdlib/atexit.c` and the loop of `functions/stdlib/exit.c` |
| `include/signal.h` | `platform/example/include/signal.h` (C99's part of it; what POSIX.1-2024 adds is yalibc's own) |
| `src/signal/signal.c` | `platform/example/functions/signal/signal.c` (the table it sets is POSIX's `struct sigaction`, yalibc's own) |
| `src/signal/raise.c` | `platform/example/functions/signal/raise.c` (the same, and its way into POSIX's sending, `__yalibc_sig_hook`) |
| `include/locale.h` | `struct lconv` of `include/locale.h` |
| `tests/c99small/` | the TEST sections of the files above |

`strtok`, `isblank`, `iscntrl`, `isgraph`, `isprint`, `_Exit`, `getenv`, `system`, `abort`,
`setlocale` and `localeconv` are yalibc's own: PDCLib's `strtok` goes through its bounds-checked
`strtok_s` core, its `ctype.h` through a locale table, its `_Exit` flushes, its `getenv` and `system`
reach a POSIX host, its `abort` calls `exit`, and its `setlocale` loads locale files.

The rest of `stdio.h` — the scanf family's core, its scan list's membership test (which was adapted
from PDCLib's `IN_SCANSET` until the core was written over both character widths), its floating
conversions, its six entry points, `gets`, `freopen`, `tmpnam` and `tmpfile` — is yalibc's own.
PDCLib's `_PDCLIB_scan`
has no floating conversions, and against C99 its `%%` skips no white space, a `%c` that meets the end
before its width is counted as assigned, `%n` stores an `int` whatever its length modifier, a sign or
`0x` followed by the end is `EOF` rather than a matching failure, and a scan list with no closing `]`
runs past the format. Its `tmpnam` makes and removes a file to find a name, using `tmpfile`'s answer
unchecked, a null pointer when no file can be made; the example `tmpfile` loops for ever when an open
fails for any reason but an existing file; `gets` it does not have (C11 removed it); and its `freopen`
works through a `FILE` structure yalibc's is not.

`time.h` is yalibc's own, every file of it, written from C99 alone: nothing is taken from PDCLib,
whose time functions are largely the IANA tzcode, nor from anywhere else. So are the multibyte and
wide characters — `stdlib.h`'s multibyte functions, `wchar.h` and `wctype.h` — every file of them
written from C99 alone, the numeric conversions through yalibc's own `strtol` and `strtod` cores, the
wprintf and wscanf families through yalibc's own printf and scanf cores compiled a second time over
`wchar_t`, and `wcsftime` its own `strftime` compiled so.

POSIX.1-2024's functions are yalibc's own, every file of them, written from POSIX.1-2024, RFC 4291 and
RFC 5952 alone: the string functions and `strings.h`, the environment, `rand_r` and the `drand48`
family, `posix_memalign`, `reallocarray`, `qsort_r`, `getline` and `getdelim`, `asprintf` and
`vasprintf`, the memory streams, `endian.h`, `arpa/inet.h` with `netinet/in.h` and
`sys/socket.h`, `libgen.h`, `search.h`, `fnmatch.h`, `regex.h` (its compiler, both its matchers and
the comparison of matches they share), `unistd.h`'s `getopt`, `read`, `write`, `close`, `lseek`,
`isatty`, `unlink` and `sleep`, `fcntl.h` with `open` and `creat`, `stdio.h`'s `fileno` and
`fdopen`, and `time.h`'s `gmtime_r`, `localtime_r`, `asctime_r`, `ctime_r` (with the text
`asctime` shares, `__yalibc_asctime`), `strptime`, C23's `timegm`, the clocks and sleeps with their wait, `__yalibc_wait_until`, C17's `timespec_get`, and `sys/stat.h` with `fstat`,
`stat`, `lstat` and the status they share, `__yalibc_fstat`, and the paths and file status
(`sys/statvfs.h`, `sys/time.h`, `access` to `unlinkat`, `sys/stat.h`'s `chmod` to `futimens`,
`renameat`, `realpath`, `mkstemp`, `mkostemp`, `mkdtemp`), and the rest of the descriptor
functions (`dup` … `lockf`, `fcntl`, `openat`, `posix_fadvise`, `posix_fallocate`, `umask`, `readv`,
`writev`, `dprintf`, `vdprintf`, `fseeko`, `ftello`); and `putenv`, `environ` and
`secure_getenv`, `a64l` and `l64a`, `getsubopt`, the stream locks and the `_unlocked` functions,
`inet_addr` and `inet_ntoa`, and `random`, `srandom`, `initstate` and `setstate`, whose generator —
an additive feedback one over the primitive trinomials of degrees 7, 15, 31 and 63, seeded by the
minimal standard generator — is the arrangement published for BSD's `random`, written here from
that description alone, so from seed 1 it starts 1804289383, 846930886, as other systems' do; and POSIX's signals: the 32
members from `__yalibc_sig_send` to `getpid` (`src/signal/` but for `signal.c` and `raise.c`,
`strsignal`, `alarm`, `pause`, `getpid`); POSIX's process and identity
functions: the 48 members from `fork` to `pclose` (36 in `src/unistd/`, 10 in `src/sys/`, `popen` and
`pclose`) and the headers `sys/wait.h`, `sys/resource.h`, `sys/times.h` and `sys/utsname.h`; and `spawn.h` with `src/spawn/`'s 24
members, `swab`, `getentropy`, `crypt`, `encrypt`, `setkey`, `posix_openpt`, `grantpt`, `unlockpt`,
`ptsname` and `ptsname_r`; and the 33 members of the time
zone, `getdate`, the timers, `poll.h`, `sys/select.h`, `termios.h` and the terminal functions
(`tzset` to `ctermid`). Nothing is taken from PDCLib or
any other library.

C11's additions are yalibc's own, written from C11 (N1570) and C17's defect resolutions alone:
`stdalign.h`, `stdnoreturn.h`, `assert.h`'s `static_assert`, `stddef.h`'s `max_align_t`, `float.h`'s
nine new macros, `fopen`'s and `freopen`'s exclusive `x` modes, `aligned_alloc`, `at_quick_exit` and
`quick_exit`, the `_Noreturn` on the functions that do not return, `uchar.h` — `mbrtoc16`,
`c16rtomb`, `mbrtoc32` and `c32rtomb` over `wchar.h`'s `mbrtowc` and `wcrtomb`, `c16rtomb` holding a
high surrogate as DR 488 reads §7.28.1.2 and, where `wchar_t` is wider than 16 bits, completing it
with its low one, as `mbrtoc16` gives a character past U+FFFF in two calls — and `threads.h`, its 25 functions over the one thread a
program has and the table of thread-specific storage they share, `__yalibc_tss`. `fenv.h`, its 11
functions and `__yalibc_fe_dfl_env`, is written from C17 §7.6 alone, and `tgmath.h`, its 60 macros,
from §7.25 and §6.5.1.1 alone. POSIX.1-2024's text and message
headers — `iconv.h`, `libintl.h`, `nl_types.h`, `monetary.h`, `fmtmsg.h`, `syslog.h` — and `wchar.h`'s
twelve POSIX functions are written from their pages of POSIX.1-2024 alone, as are `sys/mman.h`,
`sys/ipc.h`, `sys/shm.h`, `sys/sem.h`, `sys/msg.h`, `mqueue.h`, `aio.h` and `devctl.h` with their 42
functions and the internals they share (`__yalibc_mapping_find`, `__yalibc_aio_done`).

## License

ISC (`LICENSE`). The files adapted from PDCLib keep their CC0 credit headers.
