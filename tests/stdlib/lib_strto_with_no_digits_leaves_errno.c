// Bitty8's library sets `errno` only for a value out of range (C99 §7.20.1.4p8).
#include "test.h"
#include "strto_prelude.h"
int main(void) { sl("", 10); sl("-", 0); sl("z", 10); su("", 0); su("+", 16); printf("\n"); return 0; }
