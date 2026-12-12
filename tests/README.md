# yalibc's tests

Each test is a C program and the files beside it that say what it must do. Nothing here belongs to
one toolchain: a runner compiles each program against yalibc, runs it and compares. yalibc's own
runner, `tests/run.sysl`, does so on the host (§ Running the suite); a port's runner does so for its
target.

```
tests/<area>/<name>.c        the program
tests/<area>/<name>.out      exactly what it prints on stdout
```

A program may have, beside it:

| file | what it says |
|---|---|
| `<name>.int16.out`, `<name>.int32.out` | what it prints with a 16- and a 32-bit `int`, where the two differ; they take the place of `<name>.out`, and the two come together |
| `<name>.exit` | its exit status, a decimal number on one line; with no file it is 0. A program ended by `abort()` (a failing `assert` among them) has status 134, 128 + SIGABRT, as a shell reports it, so an abort never passes for a return of 0 |
| `<name>.in` | what it reads from stdin; with no file stdin is empty |
| `<name>.double32.out` | what it prints when `double` is IEEE binary32 as well as when it is binary64; a toolchain with a binary32 `double` runs it that way too. Given alone, with no `.out` of any kind, it marks a program only a binary32 `double` runs as it means (one printing what binary32 alone rounds to), which runs that way alone |
| `<name>.signed-char.out` | what it prints when plain `char` is signed; a toolchain that can sign plain `char` runs it that way too |
| `<name>.time` | the calendar time `time()` answers, in seconds since the Epoch |
| `<name>.err` | exactly what it writes on stderr; with no file, nothing |
| `<name>.merged.out` | exactly what it writes on stdout and stderr together, in the order the bytes were written; it takes the place of `<name>.out` and `<name>.err`, for a program whose point is how the two streams interleave |
| `<name>.ttys` | the standard streams told they are terminals, one name a line (`stdin`, `stdout`, `stderr`); with no file none is. Whether a stream is line-buffered follows from it, which is the library's behaviour |
| `<name>.nocompile` | (empty) the program must NOT compile: it passes where the compiler refuses it, and takes no `.out`; the diagnostic's text is the compiler's own and is not checked |
| `<name>.int16.nocompile`, `<name>.int32.nocompile` | (empty) the program must not compile with that width of `int`; the other width takes its own `.out` or `.nocompile`, as `<name>.int16.out` and `<name>.int32.out` come together |
| `<name>.build` | the builds of the library it runs over, one name a line (below); with no file, `default` alone |
| `<name>.files/` | the files its root directory starts with, each at its path beneath the directory |
| `<name>.after/` | exactly the files its root holds when it has ended: a file missing, one of other bytes, or one left behind that the directory does not hold fails it |

A program with a `.files/` or an `.after/` runs with a root directory of its own, its file paths
served beneath it; any other runs with no root, so its file paths are refused. (An empty directory
cannot be committed, so a program needing a root starts or ends with at least one file.)

## Library builds

A configuration (`int`'s and `double`'s widths, plain `char`) changes how a program and the library
are compiled; a **build** changes which of yalibc's code the library is made of. A program runs over
the builds its `.build` names, in every configuration it runs in, each build made for that
configuration:

| build | the library |
|---|---|
| `default` | yalibc as the port builds it: the core under `src/`, with each member the port supplies under its `src/` in place of the core's of the same name, and the configuration's `math = exact` tier |
| `portable` | the same with no member of the port's in the core's place: the core's own C for every member a port may supply in its own way (`README.md` § Porting), so a program holds the portable code to what the port's gives. A port that supplies none builds it as `default` |
| `math-small` | the default with `math = small`: the double transcendental functions' small tier, `src/math/small/` (`src/manifest`), the program compiled for it too where the toolchain has a setting for the tier. The tier has no binary32 form, so it never stands beside a `.double32.out` |

A `.build` naming anything else, naming a build twice or naming none is refused. A runner builds
each named library once per configuration; a toolchain that does not make a build skips the
programs over it and says so.

Each program is compiled under its own file's name, `<name>.c` without its directories, so `__FILE__`
and `assert`'s diagnostic name it (`assert/`'s `.err` files hold `<name>.c` and the line as written).

What is a port's own — its system stubs, its heap layout, its console, the paths its sandbox
refuses, the values its headers take at its widths — is tested in the port's own `tests/` directory,
which lives with the port in its consumer's repository, in the same format, with the same helpers,
and with helpers of its own beside them. A runner reads `tests/` and the `tests/` of the port it
targets; a port's program may include the headers at the top of either. The host port's would be
`tests/host/port/tests/`.

The headers at the top of `tests/` are the programs' helpers: `test.h`, which most programs include
first (`pu`, `pd`, `ps`, `nl` print a 16-bit unsigned or signed value, a string and a newline; `sg`,
`pp`, `pm` print a comparison's sign, a pointer's offset and bytes), and the `*_prelude.h` files some
areas share. A runner puts `tests/` on the include path. A program that checks itself, as
`transcend/`'s do, includes what it needs and prints a report.

## The oracles

Some expectations are not written by hand but computed: every argument of `ctype.h`'s functions, the
printf and strtod conversions' vectors, `math.h`'s exact functions, the transcendental functions'
vectors, the `rand`, `rand_r` and `drand48` sequences. The sysl program that computes them is the **oracle**,
in `tests/gen/` (which a runner does not read): it writes each program and its `.out`, and those
files are committed, so a port needs only them, not sysl. Each oracle is independent of yalibc's code —
its values come from host clang's C library, captured once into its tables, from a high-precision
reference, from the C standard's or POSIX's own generator, or from exact arithmetic in sysl — with
one kind of exception, named in the oracle: `transcend.sysl`'s and `small.sysl`'s reports, the largest
distance from the expected values that yalibc's own run printed, where the vectors alone decide whether
a program passes. An oracle writes a program's `.build` too, where the program runs over a build but
the default (`strtod.sysl` and `printf_float.sysl` mark their hardest programs to run over `portable`).

| oracle | writes |
|---|---|
| `gen/ctype.sysl` | `ctype/` |
| `gen/printf_float.sysl` | `printf_float/` |
| `gen/strtod.sysl` | `strtod/` |
| `gen/math.sysl` | `math/`'s `mth_` sweeps (beside the hand-written programs there) |
| `gen/transcend.sysl` | `transcend/` |
| `gen/small.sysl` | `small/`, each program with a `.build` naming `math-small` |
| `gen/complex.sysl` | `complex/`'s `cx_acc_` programs: each vector's exact result (binary floating point of 320 bits over `BigInt`), rounded to the type with what is left over, so each program measures its error and holds it to D11's bound (README.md § complex.h) |
| `gen/rand.sysl` | the `.out` of `stdlib/`'s `rand` and `srand` programs and `posix_stdlib/`'s `rand_r`, 48-bit generator and `random` programs (`random`'s sequence is not POSIX's to fix: it is computed there a second way, from the generator's description) |

To regenerate, run the oracle from yalibc's root, `sysl run tests/gen/<oracle>.sysl`, and commit what
changed: a change to an oracle's tables or code is a change to what the tests expect, and `git diff`
of `tests/` shows exactly which expectations it moved. A test of several programs is written as
`<name>_1.c`, `<name>_2.c`, ….

The outputs are written for yalibc's own assumptions (`README.md` § Layout) and, beyond them, for
the shape of the target they were first run on, where a test prints it: `long` 32 bits, pointers and
`size_t` 16 bits, `wchar_t` 16 bits, and `errno.h`'s numbers Linux's. A port that differs there gives
those programs more expectation files, as the two widths of `int` have theirs; the host runner names
the programs it cannot hold to their expectation in `tests/host/skip`.

A runner runs every program at every configuration its toolchain builds and fails on any difference
in output, stderr, exit status or files left behind, naming the file. Every expectation is compared
byte for byte, UTF-8 or not. It refuses a suite with a `.c` and no `.out`, a plain `.out` (or
`.merged.out`) beside a width's own `.out` or `.nocompile`, one width's without the other's, a
width's `.out` beside its own `.nocompile`, an expected output beside a `.nocompile`, a `.merged.out`
beside an `.out` or an `.err`, a `.ttys` naming anything but a standard stream, a `.build` naming no
build, one of no such name or one twice, `math-small` beside a `.double32.out`, a `.signed-char.out`
beside a `.double32.out` alone, an expectation, a
`.files/` or an `.after/` with no program beside it, and a file of any other kind.

## Running the suite

From yalibc's root, with nothing but sysl and the host's clang:

```
sysl run tests/run.sysl
```

It builds the whole library for the host — from the layout of `src/` and `src/manifest`
(`README.md` § The manifest), over the port directory `tests/host/port/` — and runs every program
under `tests/` natively, each with its sidecars honoured. It prints each failure (the program, the
first line that differs, what it printed and what it was to print), each program it did not run with
the reason, then one line, `yalibc tests: N programs, P passed, F failed, S skipped (…)`, and exits 1
where any failed or the suite is refused.

**What the host covers.** The host has one configuration: `int` 32 bits, `double` binary64, plain
`char` as the host has it. So a program is held to `<name>.int32.out` where the pair exists (and to
`<name>.int32.nocompile`), to `<name>.signed-char.out` where plain `char` is signed and the file
exists, and to `<name>.host.out` before either, where an answer must differ on the host. It makes the
builds `default`, `portable` (the same archive, the host port supplying no member in the core's
place) and `math-small`.

**What it cannot.** A 16-bit `int` (`.int16.out`, `.int16.nocompile`) and a binary32 `double`
(`.double32.out`): a program with a `.double32.out` alone is skipped and counted. `long` is 64 bits
and pointers, `size_t` and `wchar_t` are wider than the expectations were first written for, so the
programs that print such a size or range are named in `tests/host/skip`, one a line with the reason;
their expectations stay as they are, the runner prints each as skipped, and a line naming no program
is refused. Those configurations and programs are a port's runner's to hold.

The pieces, each in a file of its own so that another target or compiler supplies another:

| file | what it holds |
|---|---|
| `tests/host/port/` | the port directory: `include/` (`errno.h`, `fcntl.h`, `setjmp.h`, the configuration header), `src/` (`__port.h`, one stub a member, `setjmp.S`, the entry, the second names), `values` (the header templates' values), `sys/` (the host's services); its `README.md` says how the stubs reach the host and what a test controls |
| `tests/host/toolchain` | every word that is the compiler's, archiver's or linker's: the commands, the flags, how an include directory and a macro are spelled, how an object, an archive and an executable are made. `YALIBC_TEST_TOOLCHAIN` names another such file |
| `tests/host/skip` | the programs not run on the host, with reasons |

`YALIBC_TEST_ONLY` holds words of which a program's `<area>/<name>` must contain one to be run;
`YALIBC_TEST_CFLAGS` adds its words to every compilation and link, and `YALIBC_TEST_KEEP` keeps the
build directory and prints its path — so `YALIBC_TEST_KEEP=1 YALIBC_TEST_CFLAGS=--coverage` leaves each
member's coverage files under `obj/`.

## The host's areas

Some areas need what a port's compiler may leave out — complex types and atomics, which C11
§6.10.8.3 makes optional — or an LP64 host's widths: an area holding a file `host-links` is one of
these, and a port's runner whose compiler or target differs does not read it (nor `host/`). The file
names the `src/` directories the area exercises; `tests/run.sysl` runs these areas with every other,
over the whole library. The paragraphs below describe them; where they speak of the host's `printf`,
the programs now print through yalibc's own.


It prints each failure — the program, the first line that differs, what it printed and what it was to
print — then `yalibc host tests: N programs, F failed`, and exits 1 where any failed or the suite is
refused. `host-links` names, one a line, the `src/` directories whose members the area's programs are
linked with (`complex`, `math`, `internal` for `complex/`). For each area the runner compiles every
source of those directories with clang (`-std=c17 -Wall -Werror -nostdinc -fno-builtin
-ffp-contract=off`) into one archive, and each program the same way, linked with it. For measuring,
`YALIBC_HOST_CFLAGS` adds its words to every compilation and link, and `YALIBC_HOST_KEEP` keeps the
build directory and prints its path — so `YALIBC_HOST_KEEP=1 YALIBC_HOST_CFLAGS=--coverage` leaves
each member's `.gcno` and `.gcda` under `obj/<area>/` for `llvm-cov gcov`:

- **Headers**: yalibc's own alone (`-nostdinc`), their templates filled for an LP64 host (`int` 32 bits,
  `long` and pointers 64) and `errno.h` the Bitty8 port's, whose numbers are yalibc's.
- **Names**: the archive comes before the host's C library on the link line, so each name yalibc
  defines — `exp`, `atan2`, `cexp` — binds to yalibc's member, in the program and within yalibc; a name the
  archive does not hold — `printf`, `putchar` — binds to the host's, called through yalibc's standard
  declaration of it. A program prints with those alone, never `stdout` or `stderr`, which name yalibc's
  own streams; `cx_prelude.h`'s helpers do so.

An area of the host runner holds programs with `.out` (or `.host.out`, which takes its place on the
host where its answer must differ from a port's — a width, say), `.exit` and `.err`, as above; any
other file is refused. A program has no input and no root. `mathhost/` runs the float members on
the host, where `long` is 64 bits: each result prints as its bits, read a byte at a time
(`fb_prelude.h`), so its `.out` is line for line what Bitty8 prints at either `int`, holding yalibc's
32-bit words (`__yalibc_u32` in `src/internal/__fp.h`) to wrapping at 2^32 whatever `long` is. A
port's second names (`ldexpf`, `nearbyintf`, … — Bitty8's `docs/libc.md` § Porting) are not yalibc's,
so on the host they bind to the host's library and an area leaves them out. `tgmathhost/` is
`tgmath.h`'s: each program of `tgmath/` (which any port runs, on real arguments) included as it is,
once with `complex.h` (`tgh_<name>.c`) and, all but `tg_alone`, once after
`#define __STDC_NO_COMPLEX__ 1` (`tgh_nc_<name>.c`), as a compiler without complex types has the
header, and the macros on complex arguments (`tgh_complex.c`); `tg_prelude.h` is both areas' helper.
(These programs ask which function a macro chooses, not what it computes, so a second name bound to
the host's library serves.) Bitty8's gate runs the host runner too
(`tests_yalibc.sysl`'s `yalibc_the_host_runner_passes_every_program`) and pins its count of programs.

Bitty8's runner is `libccheck/sh/sysl/bitty8/libccheck/yalibc_tests.sysl` in its repository: it runs
each program with `int` 16 and 32 bits, each with b8cc's peephole pass on and off, then the binary32 and
signed-`char` runs where asked, over every build a `.build` names (it makes all three), and pins the
number of programs and runs so that a test cannot vanish unnoticed.
