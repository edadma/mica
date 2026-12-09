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

The headers at the top of `tests/` are the programs' helpers: `test.h`, which every program includes
first (`pu`, `pd`, `ps`, `nl` print a 16-bit unsigned or signed value, a string and a newline; `sg`,
`pp`, `pm` print a comparison's sign, a pointer's offset and bytes), and the `*_prelude.h` files some
areas share. A runner puts `tests/` on the include path.

The outputs are written for mica's own assumptions (`README.md` § Layout) and, beyond them, for
what the Bitty8 port fixes and a test prints: `long` 32 bits, `wchar_t` 16 bits, and `errno.h`'s
numbers Linux's. A port that differs there gives those programs more expectation files, as the two
widths of `int` have theirs.

A runner runs every program at every configuration its toolchain builds and fails on any difference
in output or exit status, naming the file. It refuses a suite with a `.c` and no `.out`, a plain
`.out` beside a width's own, one width's `.out` without the other's, an expectation with no program
beside it, and a file of any other kind.

Bitty8's runner is `libccheck/sh/sysl/bitty8/libccheck/mica_tests.sysl` in its repository: it runs
each program with `int` 16 and 32 bits, each with b8cc's peephole pass on and off, then the binary32 and
signed-`char` runs where asked, and pins the number of programs and runs so that a test cannot vanish
unnoticed.
