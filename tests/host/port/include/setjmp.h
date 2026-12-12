/* Non-local jumps (C17 §7.13) on the host: a jmp_buf holds what src/setjmp.S saves, 21 words on
   arm64. setjmp is a function, not a macro, and the compiler is told it may return twice. */
#ifndef _SETJMP_H
#define _SETJMP_H

typedef long jmp_buf[21];

__attribute__((returns_twice)) int setjmp(jmp_buf env);
/* longjmp does not return (C11 §7.13.2.1), so a program read as C11 or later is told so. */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Noreturn
#endif
void longjmp(jmp_buf env, int val);

/* POSIX.1-2024's jumps that keep the mask of blocked signals: a sigjmp_buf is a jmp_buf, then
   whether sigsetjmp's savemask was not 0, then the mask it saved. sigsetjmp is assembly as setjmp
   is (src/sigsetjmp.S), and a function. */
#ifndef __YALIBC_SIGSET_T
#define __YALIBC_SIGSET_T
typedef unsigned long long sigset_t;
#endif

typedef struct {
    jmp_buf __jmp;
    int __saved;
    sigset_t __mask;
} sigjmp_buf[1];

__attribute__((returns_twice)) int sigsetjmp(sigjmp_buf env, int savemask);
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Noreturn
#endif
void siglongjmp(sigjmp_buf env, int val);

#endif
