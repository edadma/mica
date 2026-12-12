/* What the functions of the environment share (docs/libc.md § The environment). */
#ifndef __YALIBC_ENV_H
#define __YALIBC_ENV_H

#include <stddef.h>

extern char **environ;

/* The entry of the environment whose name is the n bytes at name, or NULL (getenv.c). */
char **__yalibc_env_find(const char *name, size_t n);

/* The strings setenv made, which alone are freed when they leave the environment: owns slots from
   malloc, a null one free (__yalibc_env_drop.c). */
extern char **__yalibc_env_own;
extern size_t __yalibc_env_owns;

/* Frees s and forgets it if setenv made it; nothing for any other string, putenv's among them. */
void __yalibc_env_drop(char *s);

/* Puts s, "name=value" with a name of n bytes, in the environment: in place of the variable of that
   name, whose string is dropped, or at the end of the array. mine says setenv made s. Answers 0, or
   -1 with errno ENOMEM and the environment as it was (__yalibc_env_put.c). */
int __yalibc_env_put(char *s, size_t n, int mine);

#endif
