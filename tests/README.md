# mica's tests

Each test is a C program and the files beside it that say what it must do. Nothing here belongs to
one toolchain: a port's runner compiles each program against mica, runs it and compares.

```
tests/<area>/<name>.c        the program
tests/<area>/<name>.out      exactly what it prints on stdout
```

A program may have, beside it:

| file | what it says |
|---|---|
| `<name>.int16.out`, `<name>.int32.out` | what it prints with a 16- and a 32-bit `int`, where the two differ; they take the place of `<name>.out`, and the two come together |
| `<name>.exit` | its exit status, a decimal number on one line; with no file it is 0 |
| `<name>.in` | what it reads from stdin; with no file stdin is empty |
| `<name>.double32.out` | what it prints when `double` is IEEE binary32 as well as when it is binary64; a toolchain with a binary32 `double` runs it that way too |
| `<name>.signed-char.out` | what it prints when plain `char` is signed; a toolchain that can sign plain `char` runs it that way too |
| `<name>.time` | the calendar time `time()` answers, in seconds since the Epoch |
| `<name>.err` | exactly what it writes on stderr; with no file, nothing |
| `<name>.merged.out` | exactly what it writes on stdout and stderr together, in the order the bytes were written; it takes the place of `<name>.out` and `<name>.err`, for a program whose point is how the two streams interleave |
| `<name>.ttys` | the standard streams told they are terminals, one name a line (`stdin`, `stdout`, `stderr`); with no file none is. Whether a stream is line-buffered follows from it, which is the library's behaviour |
| `<name>.nocompile` | (empty) the program must NOT compile: it passes where the compiler refuses it, and takes no `.out`; the diagnostic's text is the compiler's own and is not checked |
| `<name>.int16.nocompile`, `<name>.int32.nocompile` | (empty) the program must not compile with that width of `int`; the other width takes its own `.out` or `.nocompile`, as `<name>.int16.out` and `<name>.int32.out` come together |
| `<name>.files/` | the files its root directory starts with, each at its path beneath the directory |
| `<name>.after/` | exactly the files its root holds when it has ended: a file missing, one of other bytes, or one left behind that the directory does not hold fails it |

A program with a `.files/` or an `.after/` runs with a root directory of its own, its file paths
served beneath it; any other runs with no root, so its file paths are refused. (An empty directory
cannot be committed, so a program needing a root starts or ends with at least one file.)

What is the port's own — its system stubs (`sys/b8stubs.h` on Bitty8), its heap layout, its console —
is tested beneath `arch/<port>/tests/` in the same format, with the same helpers. A runner reads
`tests/` and the `arch/<port>/tests/` of the port it targets, never another port's.

The headers at the top of `tests/` are the programs' helpers: `test.h`, which every program includes
first (`pu`, `pd`, `ps`, `nl` print a 16-bit unsigned or signed value, a string and a newline; `sg`,
`pp`, `pm` print a comparison's sign, a pointer's offset and bytes), and the `*_prelude.h` files some
areas share. A runner puts `tests/` on the include path.

The outputs are written for mica's own assumptions (`README.md` § Layout) and, beyond them, for
what the Bitty8 port fixes and a test prints: `long` 32 bits, `wchar_t` 16 bits, and `errno.h`'s
numbers Linux's. A port that differs there gives those programs more expectation files, as the two
widths of `int` have theirs.

A runner runs every program at every configuration its toolchain builds and fails on any difference
in output, stderr, exit status or files left behind, naming the file. Every expectation is compared
byte for byte, UTF-8 or not. It refuses a suite with a `.c` and no `.out`, a plain `.out` (or
`.merged.out`) beside a width's own `.out` or `.nocompile`, one width's without the other's, a
width's `.out` beside its own `.nocompile`, an expected output beside a `.nocompile`, a `.merged.out`
beside an `.out` or an `.err`, a `.ttys` naming anything but a standard stream, an expectation, a
`.files/` or an `.after/` with no program beside it, and a file of any other kind.

Bitty8's runner is `libccheck/sh/sysl/bitty8/libccheck/mica_tests.sysl` in its repository: it runs
each program with `int` 16 and 32 bits, each with b8cc's peephole pass on and off, then the binary32 and
signed-`char` runs where asked, and pins the number of programs and runs so that a test cannot vanish
unnoticed.
