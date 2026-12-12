/* Alignment (C11 §7.15): alignas and alignof spell the keywords _Alignas and _Alignof, and the two
   macros that say so are 1. The alignments themselves are the compiler's: alignof answers 1
   for every complete object type on a target whose every alignment is 1. */
#ifndef _STDALIGN_H
#define _STDALIGN_H

#define alignas _Alignas
#define alignof _Alignof
#define __alignas_is_defined 1
#define __alignof_is_defined 1

#endif
