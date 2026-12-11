/* POSIX.1-2024's regex.h (docs/libc.md § Regular expressions): basic and extended regular
   expressions, compiled by regcomp and matched by regexec. The flags and error codes have Linux's
   values; REG_MINIMAL, which POSIX.1-2024 added, has none there and takes the next bit. regcomp,
   regexec, regerror and regfree are each their own member of libc.b8a. */
#ifndef _REGEX_H
#define _REGEX_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

/* An offset into the string matched: ssize_t's type. */
typedef @PTRDIFF_TYPE@ regoff_t;

typedef struct {
    size_t re_nsub;
    void *__re_prog;
} regex_t;

typedef struct {
    regoff_t rm_so;
    regoff_t rm_eo;
} regmatch_t;

#define REG_EXTENDED 1
#define REG_ICASE 2
#define REG_NEWLINE 4
#define REG_NOSUB 8
#define REG_MINIMAL 16

#define REG_NOTBOL 1
#define REG_NOTEOL 2

#define REG_NOMATCH 1
#define REG_BADPAT 2
#define REG_ECOLLATE 3
#define REG_ECTYPE 4
#define REG_EESCAPE 5
#define REG_ESUBREG 6
#define REG_EBRACK 7
#define REG_EPAREN 8
#define REG_EBRACE 9
#define REG_BADBR 10
#define REG_ERANGE 11
#define REG_ESPACE 12
#define REG_BADRPT 13

int regcomp(regex_t *restrict preg, const char *restrict pattern, int cflags);
int regexec(const regex_t *restrict preg, const char *restrict string, size_t nmatch, regmatch_t pmatch[restrict],
            int eflags);
size_t regerror(int errcode, const regex_t *restrict preg, char *restrict errbuf, size_t errbuf_size);
void regfree(regex_t *preg);

#endif
