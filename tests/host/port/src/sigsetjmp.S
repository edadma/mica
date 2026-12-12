/* sigsetjmp for arm64 (AAPCS64): it fills the jmp_buf at the head of the sigjmp_buf env as setjmp
   does (setjmp.S: x19 to x28, x29 and x30, the stack pointer, d8 to d15), then branches to
   __yalibc_sigsetjmp with env and savemask still in x0 and w1 and its own return address still in
   x30. That function keeps the mask of blocked signals where savemask is not 0 and returns the 0 of
   a first return to sigsetjmp's caller. A member of its own, so a program of setjmp alone links
   nothing of signal.h. */
#if defined(__aarch64__)
#if defined(__APPLE__)
#define NAME(n) _##n
#else
#define NAME(n) n
#endif

        .text
        .globl  NAME(sigsetjmp)
        .p2align 2
NAME(sigsetjmp):
        stp     x19, x20, [x0, #0]
        stp     x21, x22, [x0, #16]
        stp     x23, x24, [x0, #32]
        stp     x25, x26, [x0, #48]
        stp     x27, x28, [x0, #64]
        stp     x29, x30, [x0, #80]
        mov     x9, sp
        str     x9, [x0, #96]
        stp     d8, d9, [x0, #104]
        stp     d10, d11, [x0, #120]
        stp     d12, d13, [x0, #136]
        stp     d14, d15, [x0, #152]
        b       NAME(__yalibc_sigsetjmp)
#else
#error "the host port has sigsetjmp for arm64 alone"
#endif
