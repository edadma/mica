/* setjmp and longjmp for arm64 (AAPCS64): a jmp_buf holds the callee-saved registers x19 to x28, the
   frame pointer and return address (x29, x30), the stack pointer, and the low halves of v8 to v15
   (d8 to d15), 21 words. longjmp gives setjmp's call val as its answer, or 1 for a val of 0. */
#if defined(__aarch64__)
#if defined(__APPLE__)
#define NAME(n) _##n
#else
#define NAME(n) n
#endif

        .text
        .globl  NAME(setjmp)
        .p2align 2
NAME(setjmp):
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
        mov     w0, #0
        ret

        .globl  NAME(longjmp)
        .p2align 2
NAME(longjmp):
        ldp     x19, x20, [x0, #0]
        ldp     x21, x22, [x0, #16]
        ldp     x23, x24, [x0, #32]
        ldp     x25, x26, [x0, #48]
        ldp     x27, x28, [x0, #64]
        ldp     x29, x30, [x0, #80]
        ldr     x9, [x0, #96]
        mov     sp, x9
        ldp     d8, d9, [x0, #104]
        ldp     d10, d11, [x0, #120]
        ldp     d12, d13, [x0, #136]
        ldp     d14, d15, [x0, #152]
        cmp     w1, #0
        csinc   w0, w1, wzr, ne
        ret
#else
#error "the host port has setjmp and longjmp for arm64 alone"
#endif
