/* __yalibc_sigsetjmp: the end of sigsetjmp (docs/libc.md § Non-local jumps). A port's sigsetjmp
   fills env's jmp_buf as its setjmp does and then jumps here with its own arguments and return
   address in place, so this returns to sigsetjmp's caller: it keeps in env whether savemask asked
   for the mask of blocked signals and, where it did, the mask, and answers the 0 of a first
   return. */
#include <setjmp.h>
#include "__signal.h"

int __yalibc_sigsetjmp(sigjmp_buf env, int savemask)
{
    env[0].__saved = savemask != 0;
    if (savemask)
        env[0].__mask = __yalibc_sig_mask;
    return 0;
}
