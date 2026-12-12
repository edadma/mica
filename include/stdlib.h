/* The general utilities (C99 §7.20, C17 §7.22). Each function is its own member of
   the library; exit, _Exit and quick_exit end the program through the _exit stub and abort through
   _abort, none of them returning, and malloc grows
   the heap through the port's _sbrk. There is no command processor, and the environment is what
   setenv puts in it. A
   multibyte character is the "C" locale's UTF-8 of at most MB_CUR_MAX bytes, a wide character one
   wchar_t: of the Basic Multilingual Plane and three bytes at most where wchar_t is of 16 bits, any
   character up to U+10FFFF and four where it is wider (wchar.h). */
#ifndef _STDLIB_H
#define _STDLIB_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

#ifndef __YALIBC_WCHAR_T
#define __YALIBC_WCHAR_T
typedef @WCHAR_TYPE@ wchar_t;
#endif

#define NULL ((void *)0)

/* C11's function specifier for a function that does not return (§6.7.4), spelled only where the
   program is read as C11 or later. */
#ifndef __YALIBC_NORETURN
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#define __YALIBC_NORETURN _Noreturn
#else
#define __YALIBC_NORETURN
#endif
#endif

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define RAND_MAX 32767
#if @WCHAR_MAX@ > 0xFFFF
#define MB_CUR_MAX ((size_t)4)
#else
#define MB_CUR_MAX ((size_t)3)
#endif

/* POSIX's: waitpid's options, and what a status from wait, waitpid or system says, encoded as Linux
   does — an exit's status in bits 8–15 over zeros, a terminating signal in bits 0–6 with bit 7 for a
   core dump, a stop as 0x7F with the signal in bits 8–15. */
#define WNOHANG 1
#define WUNTRACED 2
#define WEXITSTATUS(stat_val) (((stat_val) >> 8) & 0xFF)
#define WTERMSIG(stat_val) ((stat_val) & 0x7F)
#define WSTOPSIG(stat_val) WEXITSTATUS(stat_val)
#define WIFEXITED(stat_val) (WTERMSIG(stat_val) == 0)
#define WIFSIGNALED(stat_val) (WTERMSIG(stat_val) != 0 && WTERMSIG(stat_val) != 0x7F)
#define WIFSTOPPED(stat_val) (((stat_val) & 0xFF) == 0x7F)
#define WCOREDUMP(stat_val) (((stat_val) & 0x80) != 0)

typedef struct {
    int quot;
    int rem;
} div_t;

typedef struct {
    long quot;
    long rem;
} ldiv_t;

typedef struct {
    long long quot;
    long long rem;
} lldiv_t;

int abs(int j);
long labs(long j);
long long llabs(long long j);
div_t div(int numer, int denom);
ldiv_t ldiv(long numer, long denom);
lldiv_t lldiv(long long numer, long long denom);
int atoi(const char *s);
long atol(const char *s);
long long atoll(const char *s);
long strtol(const char *restrict s, char **restrict end, int base);
unsigned long strtoul(const char *restrict s, char **restrict end, int base);
long long strtoll(const char *restrict s, char **restrict end, int base);
unsigned long long strtoull(const char *restrict s, char **restrict end, int base);
double atof(const char *s);
double strtod(const char *restrict s, char **restrict end);
float strtof(const char *restrict s, char **restrict end);
long double strtold(const char *restrict s, char **restrict end);
int rand(void);
void srand(unsigned int seed);
void *malloc(size_t size);
void *calloc(size_t nmemb, size_t size);
void *realloc(void *ptr, size_t size);
void free(void *ptr);
void qsort(void *base, size_t nmemb, size_t size, int (*compar)(const void *, const void *));
void *bsearch(const void *key, const void *base, size_t nmemb, size_t size,
              int (*compar)(const void *, const void *));
int atexit(void (*func)(void));
__YALIBC_NORETURN void exit(int status);
__YALIBC_NORETURN void _Exit(int status);
__YALIBC_NORETURN void abort(void);
char *getenv(const char *name);
int system(const char *command);
int mblen(const char *s, size_t n);
int mbtowc(wchar_t *restrict pwc, const char *restrict s, size_t n);
int wctomb(char *s, wchar_t wc);
size_t mbstowcs(wchar_t *restrict pwcs, const char *restrict s, size_t n);
size_t wcstombs(char *restrict s, const wchar_t *restrict pwcs, size_t n);

/* C11's (§7.22.3.1, §7.22.4.3, §7.22.4.7), declared to a program read as C11 or later: aligned_alloc
   over posix_memalign, and quick_exit, which calls the functions at_quick_exit registered and ends
   the program as _Exit does. */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
void *aligned_alloc(size_t alignment, size_t size);
int at_quick_exit(void (*func)(void));
_Noreturn void quick_exit(int status);
#endif

/* POSIX.1-2024's functions of stdlib.h that need no system: the
   environment setenv builds, which getenv reads, rand_r and the 48-bit generator, and the allocator's
   and qsort's POSIX forms. */
int setenv(const char *envname, const char *envval, int overwrite);
int unsetenv(const char *name);
int rand_r(unsigned *seed);
double drand48(void);
double erand48(unsigned short xsubi[3]);
long lrand48(void);
long nrand48(unsigned short xsubi[3]);
long mrand48(void);
long jrand48(unsigned short xsubi[3]);
void srand48(long seedval);
unsigned short *seed48(unsigned short seed16v[3]);
void lcong48(unsigned short param[7]);
int posix_memalign(void **memptr, size_t alignment, size_t size);
void *reallocarray(void *ptr, size_t nelem, size_t elsize);
void qsort_r(void *base, size_t nel, size_t width, int (*compar)(const void *, const void *, void *), void *arg);

/* More of them: putenv,
   whose string itself joins the environment, secure_getenv, the radix-64 conversions, the additive
   feedback generator and the suboption parser. */
int putenv(char *string);
char *secure_getenv(const char *name);
long a64l(const char *s);
char *l64a(long value);
long random(void);
void srandom(unsigned seed);
char *initstate(unsigned seed, char *state, size_t size);
char *setstate(char *state);
int getsubopt(char **restrict optionp, char *const *restrict keylistp, char **restrict valuep);

/* Paths and temporary files (README.md § Porting): a path made absolute and plain; a file made and
   opened under a name written over a template's XXXXXX; mkdtemp, no stub making a directory, answers
   a null pointer with errno ENOSYS. */
char *realpath(const char *restrict file_name, char *restrict resolved_name);
int mkstemp(char *template);
int mkostemp(char *template, int flags);
char *mkdtemp(char *template);

/* The pseudo-terminal functions and setkey (README.md § Porting): no port's stub
   opens a pseudo-terminal, so posix_openpt fails with ENOSYS, grantpt and unlockpt with EINVAL,
   ptsname and ptsname_r with ENOTTY; setkey sets errno to ENOSYS. */
int posix_openpt(int oflag);
int grantpt(int fildes);
int unlockpt(int fildes);
char *ptsname(int fildes);
int ptsname_r(int fildes, char *name, size_t namesize);
void setkey(const char *key);

#endif
