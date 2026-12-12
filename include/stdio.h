/* Streams, formatted output and input, temporary files (C99 §7.19), and
   POSIX.1-2024's memory streams, getline, asprintf, fileno and fdopen. */
#ifndef _STDIO_H
#define _STDIO_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

/* POSIX's signed size, which getline and getdelim answer: size_t's signed type. */
#ifndef __YALIBC_SSIZE_T
#define __YALIBC_SSIZE_T
typedef @PTRDIFF_TYPE@ ssize_t;
#endif

/* POSIX's file offset, as sys/types.h has it: long, the type of fseek's offset. */
#ifndef __YALIBC_OFF_T
#define __YALIBC_OFF_T
typedef long off_t;
#endif

#define NULL ((void *)0)

#define EOF (-1)

/* BUFSIZ, FOPEN_MAX and FILENAME_MAX are the port's, written in from its
   values. */

/* The size of the buffer setbuf is handed; by default C99's least (§7.19.2). The library's own
   buffers are the port's __YALIBC_CONFIG_STREAM_BUFFER bytes. */
#define BUFSIZ @BUFSIZ@

/* Streams open at once, the three standard ones among them: the port's value, its limit
   on descriptors. */
#define FOPEN_MAX @FOPEN_MAX@

/* The longest path and its NUL, the port's value. */
#define FILENAME_MAX @FILENAME_MAX@

/* tmpnam's names, tmp000 to tmp999, and its NUL. */
#define L_tmpnam 7
#define TMP_MAX 1000

#define _IOFBF 0
#define _IOLBF 1
#define _IONBF 2

#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

/* wchar.h's mbstate_t: the bits of a character mbrtowc has read part of and the continuation bytes it
   still needs, none in the initial state; __wc is wide enough for the one wide character ungetwc
   keeps in a stream's. */
#ifndef __YALIBC_MBSTATE
#define __YALIBC_MBSTATE
struct __yalibc_mbstate {
#if @WCHAR_MAX@ > 0xFFFF
    @UINT32_TYPE@ __wc;
#else
    unsigned short __wc;
#endif
    unsigned char __need;
};
#endif

/* A stream. Its buffer holds input, buf[pos..len), while the stream is reading and output,
   buf[0..len), otherwise; `one` is the one-byte buffer of an unbuffered stream and `back` ungetc's
   byte. `state` is a wide-oriented stream's conversion state (C99 §7.19.2p6), and its __wc the wide
   character ungetwc pushed back. A slot of the table whose flags allow neither reading nor writing is
   free. The name FILE is wchar.h's too, under the same guard. */
struct __yalibc_file {
    unsigned char *buf;
    size_t size;
    size_t pos;
    size_t len;
    int fd;
    unsigned flags;
    unsigned char one;
    unsigned char back;
    struct __yalibc_mbstate state;
};
#ifndef __YALIBC_FILE
#define __YALIBC_FILE
typedef struct __yalibc_file FILE;
#endif

/* Every stream, stdin, stdout and stderr in the first three slots. */
extern FILE __yalibc_files[FOPEN_MAX];

#define stdin (&__yalibc_files[0])
#define stdout (&__yalibc_files[1])
#define stderr (&__yalibc_files[2])

/* A file position for fgetpos and fsetpos: the byte offset ftell answers. */
typedef long fpos_t;

/* stdarg.h's va_list, which stdio.h may not define under that name (C99 §7.19.1p1). */
#ifndef __YALIBC_VA_LIST
#define __YALIBC_VA_LIST
typedef @VA_LIST_TYPE@ __yalibc_va_list;
#endif

int remove(const char *filename);
int rename(const char *old, const char *new);
int renameat(int oldfd, const char *old, int newfd, const char *new);
FILE *tmpfile(void);
char *tmpnam(char *s);
FILE *fopen(const char *restrict filename, const char *restrict mode);
FILE *freopen(const char *restrict filename, const char *restrict mode, FILE *restrict stream);
int fclose(FILE *stream);
int fflush(FILE *stream);
void setbuf(FILE *restrict stream, char *restrict buf);
int setvbuf(FILE *restrict stream, char *restrict buf, int mode, size_t size);
int fgetc(FILE *stream);
int getc(FILE *stream);
int getchar(void);
char *fgets(char *restrict s, int n, FILE *restrict stream);
/* gets is C99's alone: C11 removed it (N1570 Foreword p6), so it is declared only to a C99 program;
   the member stays for one. */
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ < 201112L
char *gets(char *s);
#endif
int ungetc(int c, FILE *stream);
int fputc(int c, FILE *stream);
int putc(int c, FILE *stream);
int putchar(int c);
int fputs(const char *restrict s, FILE *restrict stream);
int puts(const char *s);
size_t fread(void *restrict ptr, size_t size, size_t nmemb, FILE *restrict stream);
size_t fwrite(const void *restrict ptr, size_t size, size_t nmemb, FILE *restrict stream);
int fgetpos(FILE *restrict stream, fpos_t *restrict pos);
int fseek(FILE *stream, long offset, int whence);
int fsetpos(FILE *stream, const fpos_t *pos);
long ftell(FILE *stream);
void rewind(FILE *stream);
int feof(FILE *stream);
int ferror(FILE *stream);
void clearerr(FILE *stream);
void perror(const char *s);
int fprintf(FILE *restrict stream, const char *restrict format, ...);
int printf(const char *restrict format, ...);
int sprintf(char *restrict s, const char *restrict format, ...);
int snprintf(char *restrict s, size_t n, const char *restrict format, ...);
int vfprintf(FILE *restrict stream, const char *restrict format, __yalibc_va_list arg);
int vprintf(const char *restrict format, __yalibc_va_list arg);
int vsprintf(char *restrict s, const char *restrict format, __yalibc_va_list arg);
int vsnprintf(char *restrict s, size_t n, const char *restrict format, __yalibc_va_list arg);
int fscanf(FILE *restrict stream, const char *restrict format, ...);
int scanf(const char *restrict format, ...);
int sscanf(const char *restrict s, const char *restrict format, ...);
int vfscanf(FILE *restrict stream, const char *restrict format, __yalibc_va_list arg);
int vscanf(const char *restrict format, __yalibc_va_list arg);
int vsscanf(const char *restrict s, const char *restrict format, __yalibc_va_list arg);

/* POSIX.1-2024's dprintf and vdprintf, fprintf to a descriptor, and fseeko and ftello, fseek and
   ftell with an off_t. */
int dprintf(int fildes, const char *restrict format, ...);
int vdprintf(int fildes, const char *restrict format, __yalibc_va_list arg);
int fseeko(FILE *stream, off_t offset, int whence);
off_t ftello(FILE *stream);

/* POSIX.1-2024's functions of stdio.h that need no system: the memory streams,
   getline and getdelim, and the asprintf family. */
ssize_t getdelim(char **restrict lineptr, size_t *restrict n, int delimiter, FILE *restrict stream);
ssize_t getline(char **restrict lineptr, size_t *restrict n, FILE *restrict stream);
int asprintf(char **restrict ptr, const char *restrict format, ...);
int vasprintf(char **restrict ptr, const char *restrict format, __yalibc_va_list ap);
FILE *fmemopen(void *restrict buf, size_t max_size, const char *restrict mode);
FILE *open_memstream(char **bufp, size_t *sizep);

/* POSIX.1-2024's functions of stdio.h over descriptors. */
int fileno(FILE *stream);
FILE *fdopen(int fildes, const char *mode);

/* POSIX.1-2024's stream locks and the functions that skip them. There
   is one thread, which always holds every lock: locking does nothing, ftrylockfile answers 0, and
   each _unlocked function is the function it is named after. */
void flockfile(FILE *file);
int ftrylockfile(FILE *file);
void funlockfile(FILE *file);
int getc_unlocked(FILE *stream);
int getchar_unlocked(void);
int putc_unlocked(int c, FILE *stream);
int putchar_unlocked(int c);

/* POSIX.1-2024's stream to or from a command (README.md § Porting): no process can
   be made to run one, so popen fails as fork does and pclose finds no child. */
FILE *popen(const char *command, const char *mode);
int pclose(FILE *stream);

/* The controlling terminal's path, which no path names: the empty string, of L_ctermid bytes with
   its NUL (README.md § Terminals). */
#define L_ctermid 1
char *ctermid(char *s);

#endif
