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

#endif
