/* Non-local jumps (C99 §7.13, docs/libc.md § Non-local jumps). A jmp_buf holds SP, Y and the return
   address of the setjmp call that filled it; setjmp and longjmp are assembly members of libc.b8a,
   and setjmp is a function, not a macro. With a 32-bit int (-mint32) a jmp_buf is twelve bytes, and
   longjmp keeps val's high word in its fourth word. */
#ifndef _SETJMP_H
#define _SETJMP_H

typedef int jmp_buf[3];

int setjmp(jmp_buf env);
/* longjmp does not return (C11 §7.13.2.1), so a program read as C11 or later is told so. */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Noreturn
#endif
void longjmp(jmp_buf env, int val);

/* POSIX.1-2024's jumps that keep the mask of blocked signals: a sigjmp_buf is a jmp_buf, then
   whether sigsetjmp's savemask was not 0, then the mask it saved. sigsetjmp is an assembly member
   as setjmp is, and a function. */
#ifndef __YALIBC_SIGSET_T
#define __YALIBC_SIGSET_T
typedef unsigned long long sigset_t;
#endif

typedef struct {
    jmp_buf __jmp;
    int __saved;
    sigset_t __mask;
} sigjmp_buf[1];

int sigsetjmp(sigjmp_buf env, int savemask);
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Noreturn
#endif
void siglongjmp(sigjmp_buf env, int val);

#endif
