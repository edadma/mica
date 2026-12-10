/* What regex.h's members share (docs/libc.md § Regular expressions): the program regcomp compiles and
   regexec runs.

   A program is a run of instructions, each an opcode byte and its operands, 16-bit operands low byte
   first. A jump's operand is a signed offset from the end of its instruction, so a block of code moved
   whole keeps its jumps. The matcher keeps a position in the string and an array of slots: record r
   has slot 2r, where it started, and 2r + 1, where it ended, -1 for neither. A record is a capturing
   subexpression, a repetition (its whole span), or the body of a repetition that is not itself a
   subexpression (its last iteration); records are numbered in the order their text starts in the
   pattern, a repetition before the atom it repeats, and that order is the order in which matches are
   compared (regexec.c). */
#ifndef __MICA_REGEX_H
#define __MICA_REGEX_H

#include <regex.h>

enum {
    R_CHAR,  /* c: the byte c (lower case under REG_ICASE, the string's byte folded to compare) */
    R_ANY,   /* any byte; under REG_NEWLINE not '\n' */
    R_SET,   /* 32 bytes: the set, bit c % 8 of byte c / 8 */
    R_BOL,   /* the beginning of the string or, under REG_NEWLINE, of a line */
    R_EOL,   /* the end of the string or, under REG_NEWLINE, of a line */
    R_BREF,  /* n: what subexpression n matched, again */
    R_SAVE,  /* s: slot s is the position */
    R_RESET, /* a b: slots a to b - 1 are -1 */
    R_SPLIT, /* d: go on, and also from the end + d */
    R_JMP,   /* d: go on from the end + d */
    R_LOOP,  /* s d: from the end + d unless the position is slot s's, the iteration having been empty */
    R_STAR,  /* m n: the one-byte instruction after it, m to n times (n 0xFFFF: no bound) */
    R_MATCH  /* the end of the pattern */
};

/* Each instruction's length, by opcode. */
#define __MICA_RE_LENGTHS { 2, 1, 33, 1, 1, 2, 3, 5, 3, 3, 5, 5, 1 }

/* The longest program, in bytes: past it regcomp answers REG_ESPACE. */
#define __MICA_RE_PROG_MAX 8192

/* The most entries regexec's backtracking stack holds: past it regexec answers REG_ESPACE. */
#define __MICA_RE_STACK_MAX 1024

#define __MICA_RE_FOREVER 0xFFFFu

struct __mica_re {
    unsigned char *code;
    unsigned short *map;  /* subexpression i's record, for i from 1 to re_nsub */
    unsigned char *dir;   /* per record: 1 when a shorter match of it is the better (a minimal repetition) */
    unsigned short nrec;
    int cflags;
};

#endif
