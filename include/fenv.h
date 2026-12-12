/* Floating-point environment (C17 §7.6, README.md § fenv.h). yalibc's floating arithmetic is a
   port's own (software in a runtime, or the processor's) and records no exception flag and knows one
   rounding direction, to nearest, so this header names exactly that: FE_TONEAREST and no exception
   macro, since §7.6p6 defines each FE_ exception only where these functions support it, and
   FE_ALL_EXCEPT is therefore 0. The environment is that one state; FE_DFL_ENV points at it. Each
   function answers as §7.6.2-7.6.4 require of such an implementation: the exception functions succeed
   for an argument of 0 and refuse any other (it names no supported exception), fetestexcept finds
   nothing set, fegetround answers FE_TONEAREST and fesetround establishes it alone, and the
   environment functions succeed, non-stop mode being the only mode there is. FLT_ROUNDS stays 1.
   #pragma STDC FENV_ACCESS is accepted and changes nothing. Each function is its own member. */
#ifndef _FENV_H
#define _FENV_H

typedef struct {
    unsigned char __round;
} fenv_t;

typedef unsigned char fexcept_t;

#define FE_TONEAREST 0
#define FE_ALL_EXCEPT 0

extern const fenv_t __yalibc_fe_dfl_env;
#define FE_DFL_ENV (&__yalibc_fe_dfl_env)

int feclearexcept(int excepts);
int fegetexceptflag(fexcept_t *flagp, int excepts);
int feraiseexcept(int excepts);
int fesetexceptflag(const fexcept_t *flagp, int excepts);
int fetestexcept(int excepts);
int fegetround(void);
int fesetround(int round);
int fegetenv(fenv_t *envp);
int feholdexcept(fenv_t *envp);
int fesetenv(const fenv_t *envp);
int feupdateenv(const fenv_t *envp);

#endif
