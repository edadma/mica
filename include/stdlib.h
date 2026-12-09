/* The general utilities (C99 §7.20, docs/libc.md). Each function is its own member of libc.b8a;
   exit and _Exit end the program through the _exit stub and abort through _abort, and malloc grows
   the heap through _sbrk (sys/b8stubs.h). There is no command processor, and the environment is what
   setenv puts in it. A
   multibyte character is the "C" locale's UTF-8 of at most MB_CUR_MAX bytes, a wide character one
   wchar_t of the Basic Multilingual Plane (docs/libc.md § Multibyte and wide characters). */
#ifndef _STDLIB_H
#define _STDLIB_H

#include <@CONFIG_HEADER@>

#ifndef __MICA_SIZE_T
#define __MICA_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

#ifndef __MICA_WCHAR_T
#define __MICA_WCHAR_T
typedef @WCHAR_TYPE@ wchar_t;
#endif

#define NULL ((void *)0)

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define RAND_MAX 32767
#define MB_CUR_MAX ((size_t)3)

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
long strtol(const char *s, char **end, int base);
unsigned long strtoul(const char *s, char **end, int base);
long long strtoll(const char *s, char **end, int base);
unsigned long long strtoull(const char *s, char **end, int base);
double atof(const char *s);
double strtod(const char *s, char **end);
float strtof(const char *s, char **end);
long double strtold(const char *s, char **end);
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
void exit(int status);
void _Exit(int status);
void abort(void);
char *getenv(const char *name);
int system(const char *command);
int mblen(const char *s, size_t n);
int mbtowc(wchar_t *restrict pwc, const char *restrict s, size_t n);
int wctomb(char *s, wchar_t wc);
size_t mbstowcs(wchar_t *restrict pwcs, const char *restrict s, size_t n);
size_t wcstombs(char *restrict s, const wchar_t *restrict pwcs, size_t n);

/* POSIX.1-2024's functions of stdlib.h that need no system (docs/libc.md § POSIX utilities): the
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

#endif
