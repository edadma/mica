; int sigsetjmp(sigjmp_buf env, int savemask): setjmp's saving into the jmp_buf env starts with
; (setjmp.s: SP on entry, Y, the return address), then the mask of blocked signals where savemask is
; not 0 (POSIX.1-2024, docs/libc.md § Non-local jumps). The mask is C's to keep: with the stack as
; it was on entry this jumps to __yalibc_sigsetjmp, which reads the same two arguments, stores the
; mask and returns the 0 to sigsetjmp's caller, in D or in X:D as its int is. So the one member
; serves either width of int.

        .global sigsetjmp

sigsetjmp:
        MOV  X, SP
        MOV  D, X               ; D = SP on entry
        LD   X, [SP+2]          ; X = env
        ST   [X+0], D
        ST   [X+2], Y
        LD   D, [SP+0]          ; the return address
        ST   [X+4], D
        JMP  __yalibc_sigsetjmp
