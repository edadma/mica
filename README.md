# yalibc

**yalibc** is a small C library, a C99 core with C17's headers — `string.h`, `ctype.h`, `stdlib.h` (with C11's `aligned_alloc`, `quick_exit` and `at_quick_exit`), `inttypes.h`, `stdio.h` (streams,
files, temporary files and the `printf` and `scanf` families with exact floating conversions), `math.h` (the exact functions and
the transcendental ones, each within 1 ulp, the float forms in float arithmetic of their own), `setjmp.h`, `assert.h`, `signal.h`, `locale.h` (the "C" locale), `time.h` (UTC, with a 64-bit `time_t`), `wchar.h` (its wide input and output and the wprintf and wscanf families among it) and `wctype.h` (UTF-8 multibyte characters of the Basic Multilingual Plane, ASCII classified), C11's `uchar.h` (UTF-16 and UTF-32 over the same UTF-8) and the freestanding headers, C11's `stdalign.h` and `stdnoreturn.h` among them, C11's `threads.h` (one thread: a second cannot be started, and the mutexes, condition variables, `call_once` and thread-specific storage serve the one there is), C17's `fenv.h` (one rounding direction and no exception flag, § fenv.h),
with POSIX.1-2024's functions that need no system — `strings.h`, `endian.h`, `arpa/inet.h` with the
OS-free parts of `netinet/in.h` and `sys/socket.h`, `libgen.h`, `search.h`, `fnmatch.h`, `regex.h`
(basic and extended regular expressions), `unistd.h`'s `getopt` and its configuration (`sysconf`,
`pathconf`, `fpathconf`, `confstr`; § Configuration), the types and constants of `sys/types.h`,
`sys/un.h`, `netinet/tcp.h`, `cpio.h` and `tar.h`, and the additions to `string.h`, `stdlib.h` (the environment, `drand48`, `posix_memalign`),
`stdio.h` (`getline`, `asprintf`, memory streams), `time.h` (`gmtime_r`, `strptime`, `timegm`) and
`math.h` (`signgam` and the Bessel functions `j0` … `yn`, § Bessel functions) —
and the POSIX functions over a port's system stubs: `unistd.h`'s `read`, `write`, `close`, `lseek`,
`isatty`, `unlink`, `_exit` and `sleep`, `fcntl.h`'s `open` and `creat`, `stdio.h`'s `fileno` and
`fdopen`, `time.h`'s clocks and sleeps (`clock_gettime`, `clock_getres`, `clock_nanosleep`,
`nanosleep`, C17's `timespec_get`), and `sys/stat.h`'s `fstat`, `stat` and `lstat` — written as a portable core and a port for each target. It is the C library of the
[Bitty8](https://github.com/sysl-lang/bitty8) toolchain, which carries it as a submodule at `libc/`
and builds it as `libc.b8a`; Bitty8's `docs/libc.md` describes it as Bitty8 builds it, and its
§ Porting is the full account of what follows. Below, `docs/…`, `cc/…` and `libccheck/…` are paths
in the Bitty8 repository.

## Layout

| Directory | What is in it |
| --- | --- |
| `include/` | the public headers, portable templates: a `@NAME@` is written in by the port's sysroot builder — `int`'s width, the types of `size_t`, `intptr_t`, `int16_t` and `int32_t`, the limits, constants and printf and scanf length modifiers that go with them, `BUFSIZ`, `FOPEN_MAX`, `FILENAME_MAX`, and `@CONFIG_HEADER@`, the port's configuration header |
| `include/sys/`, `include/netinet/`, `include/arpa/` | POSIX's `sys/socket.h`, `netinet/in.h` and `arpa/inet.h`, the parts that need no system, `sys/stat.h`, a file's status, and the types and constants of `sys/types.h`, `sys/un.h` and `netinet/tcp.h`; `cpio.h` and `tar.h` are in `include/` |
| `src/ctype/`, `src/string/`, `src/strings/`, `src/stdlib/`, `src/stdio/`, `src/assert/`, `src/inttypes/`, `src/math/`, `src/signal/`, `src/locale/`, `src/time/`, `src/wchar/`, `src/wctype/`, `src/uchar/`, `src/endian/`, `src/arpa/`, `src/netinet/`, `src/libgen/`, `src/search/`, `src/fnmatch/`, `src/regex/`, `src/unistd/`, `src/fcntl/`, `src/sys/` (`sys/stat.h`'s), `src/threads/`, `src/fenv/` | each header's functions, one to a file, with the internals only that header uses |
| `src/complex/` | `complex.h`'s functions, each × `f` and `l`, for a compiler with complex types (§ complex.h): not built where the compiler defines `__STDC_NO_COMPLEX__`, as Bitty8's b8cc does |
| `src/stdatomic/` | `stdatomic.h`'s functions — the two fences and the four `atomic_flag` operations — for a compiler with atomic types (§ stdatomic.h): not built where the compiler defines `__STDC_NO_ATOMICS__`, as Bitty8's b8cc does |
| `src/internal/` | what several headers share: `__fp.h`, `__stdio.h`, `__yalibc_pack.c`, `__yalibc_unpack.c`, `__yalibc_fpwork.c` |
| `arch/bitty8/` | the Bitty8 port: `include/` (`errno.h`, `fcntl.h`, `setjmp.h`, `sys/b8stubs.h`), `src/__port.h`, `src/*.s` and `src/int32/`, and `tests/`, the port's own tests |
| `tests/` | yalibc's own suite: `tests/<area>/<name>.c` and the exact output it must print, with the helpers' headers at the top, and `tests/gen/`, the sysl oracles that compute the expectations of the sweeps and vectors (`tests/README.md`) |
| `tests/host/` | the host runner, `run.sysl`: the areas holding a `host-links` file, compiled with the host's clang against yalibc's headers and members and run natively (`tests/README.md` § The host runner) |
| `tests/complex/` | `complex.h` on the host: every special value of Annex G.6 for `cexp`, `clog`, `csqrt`, what `cpow` = `cexp(y clog x)` implies, `cproj`, `carg`, `cabs` and `conj`, each with its conjugate and × `f`/`l`, the branch cuts with both signed zeros, and the header (`I`, `CMPLX` in static initializers); `ccosh`, `csinh` and `ctanh` at every line of G.6.2.4–G.6.2.6 with their even/odd and conjugate symmetries, and `ccos`, `csin` and `ctan` at the same lines through iz (`cx_hyperbolic`, `cx_trig`); `cx_acc_*`, the oracle's, hold each function × `f` to D11's bound over ordinary values, the axes, moduli near 1, huge and tiny moduli, `cexp` near overflow, `cpow` to |y log x| of 2^12, and the six trigonometric and hyperbolic functions past cosh's overflow, at huge imaginary parts, near π/2 and with `ctanh`'s large real parts |
| `tests/mathhost/` | the float members on an LP64 host, each result's bits line for line what Bitty8 prints |
| `tests/bessel/`, `tests/besselhost/` | the Bessel functions against an oracle's exact values (§ Bessel functions), on a port and on the host; their values at the edges and their errors are `tests/posix_math/`'s |
| `tests/fenv/`, `tests/fenvhost/` | `fenv.h` (§ fenv.h): the header alone and its macros in `#if`, every function's answer for 0, `FE_ALL_EXCEPT`, `FE_TONEAREST` and values naming nothing supported, and the environment round trips; `fenvhost/` runs the same programs on the host |
| `tests/stdinthost/` | `stdint.h`'s 32-bit types on an LP64 host, where they are `int` and `unsigned int`: their sizes and types, their limits' and constants' types, `inttypes.h`'s 32-bit `PRI` and `SCN` macros through the host's `printf` and `sscanf`, `char32_t`, `wint_t`'s limits, and the 32-bit byte swaps; and the pointer-width types, `long` and `unsigned long` there: `INTPTR_MIN` to `SIZE_MAX` with their types and values, in `#if` too, the `PTR` `PRI` and `SCN` macros, `limits.h`'s `LONG_MIN`, `LONG_MAX` and `ULONG_MAX`, and `SSIZE_MAX` |
| `tests/stdatomic/` | `stdatomic.h` on the host: every generic function, plain and explicit, on each of the 37 atomic types (`at_generics`); every order each operation takes, both fences as macro and function (`at_orders`); `atomic_flag`'s returns, both forms, each order, each argument evaluated once (`at_flag`); the lock-free macros in `#if`, each type's identity and `atomic_is_lock_free`, `kill_dependency`, `ATOMIC_VAR_INIT` (`at_header`); the header's namespace (`at_namespace`); pointers stepping by elements and structs and floats compared by representation (`at_pointer_struct`); and wraparound at both ends of each width, signed included (`at_wrap`). One thread only: the host runner links yalibc and the host's C library but no thread library a program could reach through yalibc's headers |

The core is plain C99, its headers C17: what C11 added (`_Noreturn` on the functions that do not
return, `static_assert`, `max_align_t`, `float.h`'s new macros, `aligned_alloc` and the quick exit) is
declared only to a program read as C11 or later (`__STDC_VERSION__ >= 201112L`), and `gets`, which C11
removed, only to one read as C99. Every internal name of it begins `__yalibc_` (`__YALIBC_` for a macro); a port's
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
(`__YALIBC_BESSEL_DOUBLE`), with the tier's own `sin`, `cos`, `log` and `sqrt`. Both work in the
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
programs, since the pairs are slow on an 8-bit machine, the small tier's and the float functions' —
and `tests/besselhost/`, the same on the host runner. `tests/posix_math/` holds the values, the
symmetries and every error above, for the exact tier, the small tier and a binary32 `double`, and
`signgam`.

**Porting.** The Bessel functions and `signgam` are portable C over `math.h`'s other functions: a
port supplies nothing for them, and a library built without the transcendental functions is built
without them.

`complex.h` is written for a compiler that has complex types: `complex`, `_Complex_I` and `I` (a
`float complex` constant, there being no imaginary type — Annex G is not claimed, so neither
`imaginary` nor `_Imaginary_I` is defined), `CMPLX`, `CMPLXF` and `CMPLXL` (clang's
`__builtin_complex`: neither part changed, so an infinite, NaN or −0 imaginary part stays as given,
and each initializes an object of static storage duration), and `creal`, `cimag`, `conj`, `cproj`,
`carg`, `cabs`, `cexp`, `clog`, `csqrt`, `cpow`, `ccosh`, `csinh`, `ctanh`, `ccos`, `csin` and
`ctan`, each with its `f` and `l` forms (`long double` is binary64, so each `l` function is its
`double` one). They are computed from yalibc's own `math.h`: `cabs` is `hypot`, `carg` is `atan2`,
and the rest use `exp`, `log`, `log1p`, `sqrt`, `hypot`, `atan2`, `cos`, `sin`, `tan`, `cosh`,
`sinh` and `tanh`, and `cpow`, `ccosh`, `csinh` and `ctanh` the pair kernels beneath them
(`src/math/__math.h`). `ccos`, `csin` and `ctan` are `ccosh(iz)`, `−i csinh(iz)` and `−i ctanh(iz)`,
as Annex G.6 defines them, so their special values and signs are those three's at iz. `ccosh` and
`csinh` take e^|x|/2 for cosh x and sinh x from |x| = 22 (12 for `float`), squaring e^(|x|/2), so
a part overflows only where its value does — `ccosh(710 + i)` is finite, and `ccosh(1000 + i10^-300)`'s
imaginary part too. `ctanh` is (sinh x cosh x + i sin y cos y) / (sinh² x + cos² y), the
denominator a sum of squares with no cancellation, carried as pairs; from |x| = 22 (10 for `float`)
it is ±1 + i·4 sin y cos y e^−2|x|, a signed zero once that underflows, never NaN. Every special value of Annex G.6 is given exactly, both signed zeros taken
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
  conj x still gives conj(x^y).

Accuracy is D11's: `cabs` and `carg` within 1 ulp (they are `hypot` and `atan2`), and `cexp`,
`clog`, `csqrt`, `cpow` and the six trigonometric and hyperbolic functions within 4 ulps per part where the part is at least 2^-26 (2^-12 for
`float`) of the result's modulus, and within 4 ulps of the modulus where it is smaller —
cancellation makes such a part's own relative error unbounded — save where the modulus overflows the
type, when a finite part is held to 4 ulps of its own. `cpow` holds it while |y log x| is
below 2^12: log x and y log x are carried as pairs to some 2^-66 (`__yalibc_log_dd`'s), an error that
|y log x| multiplies, so past that the bound grows with it — the result itself being that
sensitive to x's and y's last bits. `cpowf` is `cpow`'s pair computation rounded to `float`. The
oracle `tests/gen/complex.sysl` checks every function against a 320-bit reference
(`tests/README.md`).

Bitty8 does not build it: b8cc has no complex types and defines `__STDC_NO_COMPLEX__`, which lets an
implementation leave the header out (C11 §6.10.8.3), so neither the header nor `src/complex/`'s
members are in Bitty8's sysroot or `libc.b8a`. Its tests run on the host (`tests/complex/`, through
`tests/host/run.sysl`).

## Configuration

`unistd.h` claims POSIX.1-2024 (`_POSIX_VERSION` and `_POSIX2_VERSION` 202405L) and not the XSI
option: XSI's least `PATH_MAX` is 1024 and yalibc's is 256, so `_XOPEN_VERSION` and the `_XOPEN_`
options are left out and `sysconf` answers -1 for them. Each option POSIX makes mandatory is 202405L
(or greater than zero where its page asks only that); an optional one is 202405L where its functions
work here — `_POSIX_ADVISORY_INFO`, `_POSIX_CPUTIME`, `_POSIX_FSYNC` and `_POSIX_SYNCHRONIZED_IO`
among them — and `_POSIX_ASYNC_IO` is 1; one whose functions can only fail here is 0, supported for
compilation, and `sysconf` answers -1 for it. `limits.h` holds the minimum-or-more values a small
system has: `PATH_MAX` 256, `NAME_MAX` 255, `NGROUPS_MAX` 8 (`sysconf`'s `_SC_STREAM_MAX` is `FOPEN_MAX`); there is no
`PTHREAD_THREADS_MAX` or `TIMER_MAX` (indeterminate) and `sysconf` answers -1 for them. `sysconf`
answers `_SC_CLK_TCK` 100, `_SC_PAGESIZE` 256 and `_SC_NSIG` 40, and -1 with `EINVAL` for a name of no
variable. `pathconf` and `fpathconf` answer the same values for every file (`__yalibc_pathconf`'s
table), after `stat` or `fstat` finds it; `confstr`'s `_CS_PATH` is `/bin:/usr/bin`, the threads flags, the
environment and the width-restricted environments are empty strings, and a programming environment's
flags have no value (none is supported, `int` being narrower than ILP32's): 0, `errno` unchanged. The types of `sys/types.h` are re-homed under `__YALIBC_<TYPE>` guards in every header that
must declare one too (`intptr_t` among them, in `stdint.h` and `unistd.h`).

## fenv.h

`fenv.h` (C17 §7.6) is the minimal one an implementation may give: its floating arithmetic rounds to
nearest and records no exception. yalibc does not do the arithmetic — a port's compiler and runtime
do (Bitty8's soft float rounds to nearest, ties to even, and has no flags) — so the header claims only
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

Rounding modes and the five flags would need the arithmetic itself to keep them (on Bitty8, the
runtime's soft float, with the compiler honouring `FENV_ACCESS`); until a port does, this is the
honest header. One portable member per function, in `src/fenv/`, and `__yalibc_fe_dfl_env`, the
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

Bitty8 does not build it: b8cc has no atomic types and defines `__STDC_NO_ATOMICS__`, which lets an
implementation leave the header out (C17 §6.10.8.3), so neither the header nor `src/stdatomic/`'s
members are in Bitty8's sysroot or `libc.b8a`. Its tests run on the host, one thread (`tests/stdatomic/`).

## Porting

A port supplies, as newlib's syscall layer does:

1. **`__port.h`**, the one header of the port's the core includes: the system stubs' declarations and
   `_open`'s `O_` flags, `__YALIBC_CONFIG_STREAM_BUFFER` and `__YALIBC_CONFIG_SINK_BUFFER`, the bytes
   of the streams' buffers and of printf's sink, and `__YALIBC_CYCLES_PER_SECOND`, what `_clock` counts
   in a second.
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
   18,446,744,073 so that the nanoseconds are exact).
3. **`errno.h`**: `errno`, which the stubs store into, and the `E` numbers, `EBADF`, `EDOM`, `EINVAL`,
   `EMFILE`, `ENOMEM`, `ERANGE` and `ESPIPE` among them: every name POSIX.1-2024's `<errno.h>` defines,
   with Linux's numbers (EWOULDBLOCK is EAGAIN's, ENOTSUP EOPNOTSUPP's), and `strerror` has a message
   for each; and **`fcntl.h`**, with the `O_` flags `_open` takes — exactly those it has a bit for,
   spelled as `__port.h`'s headers spell them — `mode_t`, `off_t` and `open` and `creat`.
4. **`setjmp.h`, `setjmp` and `longjmp`.**
5. **The header templates' values** and the configuration header.
6. **The second names**: the `long double` forms of `math.h`'s functions and `strtold`, `nearbyint`,
   `ldexp` and `nexttoward` in each form — where `long double` is `double`, each the function it equals.

A port **may** supply its own member of the same name as one of these, which then takes the core's
place:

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
- **`__yalibc_fstat`**, the status `fstat`, `stat` and `lstat` give: `int __yalibc_fstat(int fd, struct
  stat *st)` writes `*st` with the status of the file open at `fd` and answers 0, or answers an error
  number (EBADF for an fd that is not open) with `*st` untouched; it may change `errno`, which `fstat`
  restores on success and sets to the error number on failure. The core's learns what `_isatty` and
  `_lseek` can say — a terminal is a character device, an fd that cannot seek a pipe, any other a
  regular file whose size is the offset of its end, the offset set back where it was — and gives
  fixed values for what they cannot (times 0, `st_nlink` 1, ids 0, mode 0644 for a file); a port
  whose system keeps its files' status supplies its own. A program may define its own too.
- **The inner loops** `__yalibc_halve12`, `__yalibc_quadruple` (printf's) and `__yalibc_big_mul10`,
  `__yalibc_big_mul125`, `__yalibc_big_sub`, `__yalibc_big_half` (strtod's), over the structs of
  `src/internal/__fp.h`.

Bitty8's port supplies all of these, the hooks through weak imports and the loops in assembly.

`src/stdio/__format.c`, `__yalibc_scan.c` and `__yalibc_scan_float.c` and `src/time/strftime.c` are each
**built twice**: as they stand, the narrow functions, and with `__YALIBC_WIDE_BUILD` defined, the wide
ones (`__yalibc_wformat`, `__yalibc_wscan`, `__yalibc_wscan_float`, `wcsftime`), each a member of its own
(`docs/libc.md` § Porting). The
`portable` build is the library with none of the optional ones — the core's own C in their place — and
printf's and strtod's hardest programs, and the port's inner loops, name it in a `.build` file and are
held to the same output over it (`tests/README.md`).

**A port runs `tests/` and its own `arch/<port>/tests/`** with a runner of its own (`tests/README.md`
gives the format): it compiles each program under its own name with `tests/` on the include path,
links it against yalibc, runs it at each configuration its toolchain builds — in a root directory of
its own where the test gives files — and compares what it writes on stdout and stderr, the status it
exits with and the files it leaves against the files beside it. The expectations of the sweeps and
vectors are computed by the oracles in `tests/gen/` and committed, so a port needs no sysl to run
them. Bitty8's runner, in `libccheck/` of the Bitty8 repository, runs each at `int` 16 and 32 bits
with b8cc's peephole pass on and off, plus the binary32-`double` and signed-`char` runs and the
`portable` and `math-small` builds where a test asks for them. What a port's toolchain alone can see —
sizes, the members a program links, the library's text, what the compiler emits — stays in the port's
suite.

The Bitty8 compiler carries every file of `include/`, `src/`, `arch/bitty8/include/` and `arch/bitty8/src/` (not the tests), read whole while it is compiled, and
names each one it builds from by its path here, in member order (`cc/sh/sysl/bitty8/cc/libc_sources.sysl`).
Its suite holds every file under them to being read by some configuration of the library, so a file
added here is named there in the same change (`docs/libc.md` § Porting).

## Provenance

yalibc is original work but for the files below, which are adapted from
[PDCLib](https://github.com/DevSolar/pdclib), the Public Domain C Library by Martin Baute and
contributors, released under [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (its
`COPYING.CC0`), at commit `38b588d2f97ca5346ebebfd01f05f318ef116692` (PDCLib has no tags). CC0 asks
for no credit; each file gives it anyway, naming the upstream file and the commit. Nothing was taken
from PDCLib's third-party parts (dlmalloc, the IANA tzcode). Each adapted function was checked against
C99 and fitted to yalibc's conventions; where the upstream code was wrong for C99 or a poor fit for an
8-bit target, yalibc's is its own (`docs/libc.md` § Signals says where `abort` departs from PDCLib's).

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
| `include/signal.h` | `platform/example/include/signal.h` |
| `src/signal/signal.c` | `platform/example/functions/signal/signal.c` |
| `src/signal/raise.c` | `platform/example/functions/signal/raise.c` |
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
`fdopen`, and `time.h`'s `gmtime_r`, `localtime_r`, `strptime`, C23's `timegm`, the clocks and
sleeps with their wait, `__yalibc_wait_until`, C17's `timespec_get`, and `sys/stat.h` with `fstat`,
`stat`, `lstat` and the status they share, `__yalibc_fstat`. Nothing is taken from PDCLib or
any other library.

C11's additions are yalibc's own, written from C11 (N1570) and C17's defect resolutions alone:
`stdalign.h`, `stdnoreturn.h`, `assert.h`'s `static_assert`, `stddef.h`'s `max_align_t`, `float.h`'s
nine new macros, `fopen`'s and `freopen`'s exclusive `x` modes, `aligned_alloc`, `at_quick_exit` and
`quick_exit`, the `_Noreturn` on the functions that do not return, `uchar.h` — `mbrtoc16`,
`c16rtomb`, `mbrtoc32` and `c32rtomb` over `wchar.h`'s `mbrtowc` and `wcrtomb`, `c16rtomb` holding a
high surrogate as DR 488 reads §7.28.1.2 — and `threads.h`, its 25 functions over the one thread a
program has and the table of thread-specific storage they share, `__yalibc_tss`. `fenv.h`, its 11
functions and `__yalibc_fe_dfl_env`, is written from C17 §7.6 alone.

## License

ISC (`LICENSE`). The files adapted from PDCLib keep their CC0 credit headers.
