/* What regex.h's members share (docs/libc.md § Regular expressions): the program regcomp compiles and
   regexec runs.

   A program is a run of instructions, each an opcode byte and its operands, 16-bit operands low byte
   first. A jump's operand is a signed offset from the end of its instruction, so a block of code moved
   whole keeps its jumps. The matcher keeps a position in the string and an array of slots: record r
   has slot 2r, where it started, and 2r + 1, where it ended, -1 for neither. A record is a capturing
   subexpression, a repetition (its whole span), or the body of a repetition that is not itself a
   subexpression (its last iteration); records are numbered in the order their text starts in the
   pattern, a repetition before the atom it repeats. The whole match is one record more, record nrec:
   slot 2 nrec is where it starts and 2 nrec + 1 where it ends.

   Two matches are compared by a list of keys regcomp makes (order): each names a record and what of
   it to compare. A START key: a record that took part is better than one that did not, then an
   earlier start; an END key: a later end; a SPAN key: a shorter span. The first key on which two
   matches differ decides. The list goes through the records in pattern order, each with its START;
   a minimal repetition then has its SPAN; any other record its END, except one holding a minimal
   repetition, whose END waits until the keys of the last of its parts holding one are done. A
   repetition whose atom is copied then has a HIST key, right after its START and its SPAN (a minimal
   one) or its END (one holding no minimal repetition); one holding a minimal repetition but not
   itself minimal has it right after its START, its END waiting as above. What the HIST key compares
   depends on the body:

   - A body holding no minimal repetition: the ends of the iterations before the last, compared in
     order, the later the better, and, where one list runs out first, the shorter the better (an
     iteration ending where the one before did adds nothing, XBD 9.3.6). So the iterations, from left
     to right, are each the longest the whole match allows, and the last is what the slots hold.
   - A body holding one (the mirror rule): every iteration, the last too, each as the values of the
     body's own keys (the run of the list naming the body and the records within it, XBD 9.1's
     subpatterns "from left to right"), compared iteration by iteration, the first that differs
     deciding as the body's keys decide it. So the first iteration's minimal parts are the shortest
     the whole match allows (9.4.6), then its other parts and its end as its keys order them, then
     the second iteration's, and so on: (a{1,2}?){2} on "aaa" is "a" twice, ((a{1,2}?)b?)* on "aaab"
     takes "a", "a", "ab". Where one list runs out first: when it is empty (no iteration at all), they
     are alike here and the body's START decides (one empty iteration is better than none, as 9.3.6
     allows for the only match); else the longer is the better if its next iteration matched
     something, the shorter if that iteration was empty (9.3.6 again).

   A history is kept in a slot past the whole match's (struct __yalibc_re's hist), emptied where the
   repetition starts and grown where an iteration ends (the mirror rule) or where the body starts again
   (the other). So the whole match is the longest, and each subexpression from left to right the longest
   the ones before it allow, unless a minimal repetition lies within: then every minimal repetition
   within, and each part up to the last of them in turn, comes before the length of what holds them.
   POSIX.1-2024 XBD 9.1's "(.*?).*" gives \1 empty, 9.4.6's ".*?c" stops at the first c, and so does
   "(a)(.*?)c": making a part a subexpression does not change the match. A minimal repetition whose
   body holds none, "(a{2,3})*?", takes the shortest span and within it the longest iterations from left
   to right: 9.4.6 makes the repetition shortest, and its iterations are subpatterns that are not.

   The list has a property both matchers rely on: when two partial matches stand at the same place in
   the program and the string, whatever follows treats them alike, so the better of the two now is the
   better whatever follows. What follows can only overwrite a record by running its repetition again,
   which overwrites every record within it, and every key after those on the list then names a record
   still open (whose end both will get alike) or one not yet reached. A HIST key of the first kind keeps
   it too: of two partial matches inside the same iteration, the one whose earlier iterations end later
   where they first differ, or which has fewer where one list is the start of the other, is the better
   whatever the iteration still open goes on to match. A mirror history keeps it only where neither
   partial match's open iteration is empty so far or both are: of two with equal histories up to
   iteration i, one in iteration i still and one past it, the second's iteration i (ended before now)
   against the first's (going on) is decided now, every value the first has still to take (an end, a
   start) lying past every value the second took; but when the second's next iteration began right now,
   the first's iteration i might end right now too, and which is better would hang on what follows. So
   the state machine keeps the partial matches whose innermost open iterations under the mirror rule
   began at the current position apart from the rest (__yalibc_re_vm.c), and the backtracker's best match
   is the same one. */
#ifndef __YALIBC_REGEX_H
#define __YALIBC_REGEX_H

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
#define __YALIBC_RE_LENGTHS { 2, 1, 33, 1, 1, 2, 3, 5, 3, 3, 5, 5, 1 }

/* The longest program, in bytes: past it regcomp answers REG_ESPACE. */
#define __YALIBC_RE_PROG_MAX 8192

/* The most entries the backtracker's stack holds: past it regexec answers REG_ESPACE. */
#define __YALIBC_RE_STACK_MAX 1024

/* The most steps (an instruction run or a choice taken back) the backtracker takes in one regexec:
   past it regexec answers REG_ESPACE. */
#define __YALIBC_RE_STEP_MAX 1000000UL

/* The most slot values the state machine's two tables hold together (2 x states x (2 nrec + 2)):
   past it regexec answers REG_ESPACE. */
#define __YALIBC_RE_VM_MAX 8192u

/* The most bytes the state machine's tables of order hold together (2 x mirror histories x (states +
   1)^2): past it regexec answers REG_ESPACE from the state machine and asks the backtracker. */
#define __YALIBC_RE_REL_MAX 262144UL

#define __YALIBC_RE_FOREVER 0xFFFFu

/* The kinds of key in a comparison list, in a key's low two bits above the record's number. */
enum { K_START, K_END, K_SPAN, K_HIST };

/* Not for programs: eflags bits a test sets to make regexec use one matcher. __YALIBC_REG_VM: the state
   machine alone, its REG_ESPACE not passed on to the backtracker. The state machine cannot follow a
   back-reference, so a pattern holding one goes to the backtracker whichever is asked. */
#define __YALIBC_REG_VM 0x100
#define __YALIBC_REG_BACKTRACK 0x200

struct __yalibc_re {
    unsigned char *code;
    unsigned short *map;   /* subexpression i's record, for i from 1 to re_nsub */
    unsigned char *dir;    /* per record: 1 for a minimal repetition, 2 for one whose atom is copied */
    unsigned short *order; /* the comparison's keys, record << 2 | kind */
    unsigned short *hist;  /* per record: a repetition's history slot, a body's with 0x8000; 0xFFFF none */
    unsigned short *col;   /* per history: its repetition's record (0x8000: the mirror rule), the run
                              of keys from - to its body's, and its least number of iterations: four
                              values each */
    unsigned short nrec, nkey, nhist;
    unsigned char bref;    /* 1 when the program holds a back-reference */
    int cflags;
};

/* A value past every offset: where an open record's end is taken to lie. */
#define __YALIBC_RE_PAST ((regoff_t)(((unsigned long)1 << (8 * sizeof(regoff_t) - 2)) * 2 - 1))

/* The match with the slots x (2 nrec + 2 + nhist of them) against the one with y by the keys from to
   to - 1: above 0 when x is the better, below when y is, 0 when they are alike. Two histories are
   compared by hc(ctx, the key's index, x, y), the same way round; with hc NULL a history is a rank,
   the lower the better. */
int __yalibc_re_cmp(const struct __yalibc_re *re, const regoff_t *x, const regoff_t *y, unsigned from, unsigned to,
                  int (*hc)(void *, unsigned, const regoff_t *, const regoff_t *), void *ctx);

/* The best leftmost match of re in s, of length len, into the 2 nrec + 2 slots out; with `quick`, any
   match, out untouched. 0, REG_NOMATCH or REG_ESPACE. */
int __yalibc_re_vm(const struct __yalibc_re *re, const unsigned char *s, regoff_t len, int eflags, int quick,
                 regoff_t *out);
int __yalibc_re_bt(const struct __yalibc_re *re, const unsigned char *s, regoff_t len, int eflags, int quick,
                 regoff_t *out);

/* Whether the one-byte instruction at a matches the byte ch. */
int __yalibc_re_one(const unsigned char *a, int ch, int cflags);

#endif
