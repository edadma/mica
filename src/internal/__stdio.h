/* What the stream functions and the printf and scanf families share, inside the C library. */
#ifndef __YALIBC_STDIO_INTERNAL_H
#define __YALIBC_STDIO_INTERNAL_H

#include <stdio.h>
#include <wchar.h>
#include "__port.h"

/* The bytes of the library's own stream buffers, the sysroot's stream_buffer
   (README.md § Configuration). */
#define __YALIBC_BUF __YALIBC_CONFIG_STREAM_BUFFER

/* A stream's flags. R and W are what it was opened for; IN says its buffer holds input; EOF and ERR
   are its indicators; LBF and NBF its buffering, full when neither; PROBE that stdout's buffering is
   decided by _isatty at its first write; BACK that ungetc's byte waits; HEAP that the buffer came
   from malloc; APP that its fd appends, so its waiting output lands at the end (ftell); TMP that its
   file is tmpfile's, removed when it is closed. BYTE and WIDE are its orientation (C99 §7.19.2p4),
   neither until its first byte or wide operation: __yalibc_put and __yalibc_in refuse a WIDE stream and
   set BYTE, and a wide operation refuses a BYTE stream (__yalibc_wide). On a WIDE stream BACK says that
   ungetwc's wide character waits in state.__wc. A memory stream, fmemopen's or open_memstream's, is
   told by its fd, -1 - its slot (__yalibc_mem_open). */
#define __YALIBC_R 1u
#define __YALIBC_W 2u
#define __YALIBC_IN 4u
#define __YALIBC_EOF 8u
#define __YALIBC_ERR 16u
#define __YALIBC_LBF 32u
#define __YALIBC_NBF 64u
#define __YALIBC_PROBE 128u
#define __YALIBC_BACK 256u
#define __YALIBC_HEAP 512u
#define __YALIBC_APP 1024u
#define __YALIBC_TMP 2048u
#define __YALIBC_BYTE 4096u
#define __YALIBC_WIDE 8192u

/* The stream core reaches a stream's file through these four, which are the system stubs _write,
   _read, _lseek and _close until the first memory stream is opened:
   it puts in their place the memory streams' own, which serve a negative fd, -1 - the stream's slot,
   from its memory and hand any other fd to the stub. So a program with no memory stream calls the
   stubs as before, through a pointer. __yalibc_flush.c, __yalibc_get.c, __yalibc_lseek.c and fclose.c hold
   them. */
extern __YALIBC_SYS_INT (*__yalibc_write)(__YALIBC_SYS_INT fd, const void *p, __YALIBC_SYS_UINT n);
extern __YALIBC_SYS_INT (*__yalibc_read)(__YALIBC_SYS_INT fd, void *p, __YALIBC_SYS_UINT n);
extern long (*__yalibc_lseek)(__YALIBC_SYS_INT fd, long offset, __YALIBC_SYS_INT whence);
extern __YALIBC_SYS_INT (*__yalibc_close)(__YALIBC_SYS_INT fd);

/* A memory stream's memory, one for each slot of the table: `base`, `cap` bytes, of which the
   contents run to `end`, and the position `pos`; `kind` is its __YALIBC_MEM_ flags, and an
   open_memstream's `bufp` and `sizep` are where it publishes the buffer and its size. */
struct __yalibc_mem {
    unsigned char *base;
    size_t cap;
    size_t end;
    size_t pos;
    char **bufp;
    size_t *sizep;
    unsigned char kind;
};

/* APPEND: every write goes to the end (fmemopen's a); GROW: the memory is open_memstream's, grown with
   realloc and published at bufp and sizep; OWN: fmemopen allocated it, freed when the stream closes;
   WIDE: the memory is open_wmemstream's, a GROW whose `base` holds wide characters and whose `cap`,
   `end` and `pos` count them, written by __yalibc_mem_wide. */
#define __YALIBC_MEM_APPEND 1u
#define __YALIBC_MEM_GROW 2u
#define __YALIBC_MEM_OWN 4u
#define __YALIBC_MEM_WIDE 8u

extern struct __yalibc_mem __yalibc_mems[FOPEN_MAX];

/* The writer of a WIDE memory: takes the n bytes at p, the multibyte characters a wide stream writes,
   and stores the wide characters they make at m's position; answers n, or -1 with errno set. Null
   until the first open_wmemstream sets it, so a program without one links no conversion
   (__yalibc_mem_open.c holds it). */
extern __YALIBC_SYS_INT (*__yalibc_mem_wide)(struct __yalibc_mem *m, const void *p, __YALIBC_SYS_UINT n);

/* Takes the first free slot of the table for a memory stream opened with `flags`, R and W:
   unbuffered, its fd -1 - the slot and its memory's fields zeroed, with the memory streams' reader,
   writer, lseek and close put in place of the stubs; answers it, or NULL with errno EMFILE when every
   slot is taken. */
FILE *__yalibc_mem_open(unsigned flags);

/* Begins a wide operation on f: answers EOF, setting the error indicator and
   EBADF, when f is byte-oriented; else 0, with f's conversion state made initial when f was not yet
   wide-oriented and WIDE cleared, so that __yalibc_put, __yalibc_get and __yalibc_in serve the operation.
   __YALIBC_WIDE_END(f) ends it, f wide-oriented. */
int __yalibc_wide(FILE *f);
#define __YALIBC_WIDE_END(f) ((f)->flags = ((f)->flags & ~__YALIBC_BYTE) | __YALIBC_WIDE)

/* Removes the file of f, a __YALIBC_TMP stream whose fd is closed, for fclose and exit; set by the first
   tmpfile (exit.c holds it, tmpfile.c sets it). */
extern void (*__yalibc_close_hook)(FILE *f);

/* The name of temporary file n, below TMP_MAX, written at s (L_tmpnam bytes); answers s. */
char *__yalibc_tmpname(char *s, unsigned n);

/* Writes the output waiting in f's buffer to its fd, again after a short count; answers 0, or EOF
   with the error indicator set and the waiting bytes dropped when a write fails. Nothing while f is
   reading. */
int __yalibc_flush(FILE *f);

/* Puts the n bytes at p on f, flushing as its buffering says; answers how many it took, fewer than n
   when f is not open for writing (EBADF) or a write fails. */
size_t __yalibc_put(FILE *f, const char *p, size_t n);

/* Turns f to reading, flushing its output first; answers 0, or EOF when f is not open for reading
   (EBADF, the error indicator set) or the flush fails. */
int __yalibc_in(FILE *f);

/* Reads up to n bytes of f into p, ungetc's byte first; answers how many, fewer than n at the end of
   the file (the end-of-file indicator set) or on a failed read (the error indicator set). */
size_t __yalibc_get(FILE *f, char *p, size_t n);

/* The bytes of a stream sink's buffer, the sysroot's sink_buffer: printf and fprintf hand their
   output to the stream in chunks of this many. */
#define __SINK_BUFFER __YALIBC_CONFIG_SINK_BUFFER

/* Where formatted bytes go. Each byte is stored at `at` while `room` lasts; a stream sink (one with a
   `file`) then puts the full buffer, the __SINK_BUFFER bytes before `at`, on the stream and starts it
   again, and any other sink drops the byte. `count` counts every byte, stored or dropped. */
struct __sink {
    char *at;
    size_t room;
    FILE *file;
    int count;
};

/* Formats `format` with the arguments at `ap` into `s`; answers s->count. */
int __format(struct __sink *s, const char *format, __yalibc_va_list ap);

/* A conversion's flags, each the bit of its place in "-0+ #": - 0 + space #. */
#define __YALIBC_LEFT 1u
#define __YALIBC_ZERO 2u
#define __YALIBC_PLUS 4u
#define __YALIBC_SPACE 8u
#define __YALIBC_ALT 16u

/* Writes n bytes from p, p moving on by step after each (n copies of *p when step is 0); nothing when
   n is not positive. */
typedef void __yalibc_put_n(const char *p, int n, int step);

/* A conversion __format reaches through a hook, the floating formatter or the writer of wide
   characters: c with the flags, the field width (not negative), the precision (negative when there is
   none), the arguments at *ap and what `mode` says, written through put_n; answers 0, or INT_MIN for an
   encoding error, which __format ORs into its count so that the count is negative. */
typedef int __yalibc_conv(int c, unsigned flags, int width, int prec, __yalibc_va_list *ap, int mode, __yalibc_put_n *put_n);

/* Writes the floating conversion c (one of a A e E f F g G) of the next argument at *ap — a long
   double when mode is 1, else a double — through put_n;
   answers 0. */
__yalibc_conv __yalibc_format_float;

/* __yalibc_format_float's address, or a null pointer when the port's member of this name holds it
   through a weak import and the program links no unit importing the formatter, so __format never
   pulls the formatter in (README.md § Porting;__yalibc_float_hook.c is the portable definition). */
extern __yalibc_conv *const __yalibc_float_hook;

/* What the scanf family reads: the stream `file`, or when it is null
   the string at `s`, whose NUL is its end of file; `left`, the characters the directive being executed
   may still read; and `count`, the characters read so far, which %n stores. */
struct __yalibc_scan {
    FILE *file;
    const unsigned char *s;
    size_t left;
    int count;
};

/* Executes `format` over `in`, storing through the pointers at ap; answers the input items assigned,
   or EOF for an input failure before the first conversion (__yalibc_scan.c). */
int __yalibc_scan(struct __yalibc_scan *in, const char *format, __yalibc_va_list ap);

/* The next character of `in` as an unsigned char, or EOF at its end, on a failed read or when `left`
   is 0; and c pushed back to be read again, nothing for EOF. */
int __yalibc_scan_get(struct __yalibc_scan *in);
void __yalibc_scan_unget(struct __yalibc_scan *in, int c);

/* Reads a floating input item from `in`, its first character there and not white space, and stores
   it at p, unless p is null, as a float when mod is 0 and as a double (long double) for l (L);
   answers 1, or 0 when the item read is not a matching sequence. */
int __yalibc_scan_float(struct __yalibc_scan *in, int mod, void *p);

/* __yalibc_scan_float's address, or a null pointer when the port's member of this name holds it through
   a weak import and the program links no unit importing it (__yalibc_scan_hook.c is the portable
   definition). */
extern int (*const __yalibc_scan_hook)(struct __yalibc_scan *, int, void *);

/* Writes the conversion c, 'c' or 's', of the next argument at *ap where it is or makes wide
   characters — %lc and %ls of the printf family, every c and s of
   the wprintf family: from an int or a multibyte string when `mode` has bit 0 (no l), else from a
   wint_t or a wide string, and into wide characters when it has bit 1 (__yalibc_wformat), else into
   bytes; through put_n, which takes a wide character at p for a step of 2. An encoding error sets
   errno EILSEQ and writes nothing more of the conversion. */
__yalibc_conv __yalibc_format_wide;

/* __yalibc_format_wide's address, or a null pointer when the port's member of this name holds it
   through a weak import and the program links no unit importing it, so __format never pulls it in
   and writes %lc and %ls as they stand (__yalibc_wide_hook.c is the portable definition). */
extern __yalibc_conv *const __yalibc_wide_hook;

/* Stores c, a character a %c, %s or %[ conversion read, as `mode` says:
with bit 1 clear c is a byte, gathered with those before it into a multibyte character
   (mbrtowc) that is stored as a wide character at the element (wchar_t *)p + *k — %lc, %ls and %l[
   of the scanf family; with bit 1 set c is a wide character, stored as itself there with bit 0 (the
   l modifier) and else as its multibyte character at the bytes p + *k (wcrtomb) — the wscanf
   family's, and with bit 0 the scanf family's %l[ too, which gathers a character whole to match it
   against its list before storing it. *k moves past what was stored; nothing is stored where p is
   null. c of EOF ends the conversion. Answers 0, or -1 with errno EILSEQ for an encoding error, a
   multibyte character left incomplete at the end among them. With bit 2 set it stores nothing: the
   reading stream (FILE *)p goes back c bytes from the position its read-ahead stands for, the
   read-ahead dropped — how %l[ leaves a character it stops at to be read again when the buffer no
   longer holds its bytes; answers 0, or -1 where the stream cannot move, errno as it was. */
typedef int __yalibc_scan_conv(int c, char *p, size_t *k, int mode);
__yalibc_scan_conv __yalibc_scan_wide;

/* __yalibc_scan_wide's address, or a null pointer when the port's member of this name holds it through
   a weak import and the program links no unit importing it, so that %lc, %ls and %l[ are matching
   failures (__yalibc_scan_wide_hook.c is the portable definition). */
extern __yalibc_scan_conv *const __yalibc_scan_wide_hook;

/* The wide formatted functions' cores are __format.c, __yalibc_scan.c and __yalibc_scan_float.c compiled
   a second time with __YALIBC_WIDE_BUILD defined (README.md § Porting): the same text over wchar_t
   in place of char, into members of their own, so a program of the narrow functions links what it
   would without them. Their sink and input, and their names: */

/* Where the wprintf family's wide characters go: put on the stream `file` with fputwc when there is
   one, else stored at `at` while `room` lasts and dropped after. `count` counts every character,
   stored or dropped, and is made negative by an encoding error or a failed fputwc. */
struct __yalibc_wsink {
    wchar_t *at;
    size_t room;
    FILE *file;
    int count;
};

/* Formats the wide `format` with the arguments at `ap` into `s`; answers s->count. */
int __yalibc_wformat(struct __yalibc_wsink *s, const wchar_t *format, __yalibc_va_list ap);

/* What the wscanf family reads, as struct __yalibc_scan: the wide stream `file` through fgetwc, or the
   wide string at `s`. */
struct __yalibc_wscan {
    FILE *file;
    const wchar_t *s;
    size_t left;
    int count;
};

int __yalibc_wscan(struct __yalibc_wscan *in, const wchar_t *format, __yalibc_va_list ap);

/* The next wide character of `in` — an int, so one from U+8000 up is negative where int is 16 bits,
   and U+FFFF, which is WEOF, is EOF — or EOF at its end, on a failed read or an encoding error, or when
   `left` is 0; and c pushed back to be read again, nothing for EOF. */
int __yalibc_wscan_get(struct __yalibc_wscan *in);
void __yalibc_wscan_unget(struct __yalibc_wscan *in, int c);

int __yalibc_wscan_float(struct __yalibc_wscan *in, int mod, void *p);
extern int (*const __yalibc_wscan_hook)(struct __yalibc_wscan *, int, void *);

/* The names a source built twice uses for what differs between its builds: the character of a format
   and its unsigned value, the sink or the input and the functions over them. */
#ifdef __YALIBC_WIDE_BUILD
#define __YALIBC_CHAR wchar_t
#define __YALIBC_UCHAR wchar_t
#define __YALIBC_SINK struct __yalibc_wsink
#define __YALIBC_FORMAT __yalibc_wformat
#define __YALIBC_SCAN struct __yalibc_wscan
#define __YALIBC_SCAN_CORE __yalibc_wscan
#define __YALIBC_SCAN_GET __yalibc_wscan_get
#define __YALIBC_SCAN_UNGET __yalibc_wscan_unget
#define __YALIBC_SCAN_FLOAT __yalibc_wscan_float
#define __YALIBC_SCAN_HOOK __yalibc_wscan_hook
#else
#define __YALIBC_CHAR char
#define __YALIBC_UCHAR unsigned char
#define __YALIBC_SINK struct __sink
#define __YALIBC_FORMAT __format
#define __YALIBC_SCAN struct __yalibc_scan
#define __YALIBC_SCAN_CORE __yalibc_scan
#define __YALIBC_SCAN_GET __yalibc_scan_get
#define __YALIBC_SCAN_UNGET __yalibc_scan_unget
#define __YALIBC_SCAN_FLOAT __yalibc_scan_float
#define __YALIBC_SCAN_HOOK __yalibc_scan_hook
#endif

#endif
