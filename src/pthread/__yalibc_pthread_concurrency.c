/* The concurrency level pthread_setconcurrency last set and pthread_getconcurrency reads: 0, the
   implementation's own choice, until one is set. */
#include "__pthread.h"

int __yalibc_pthread_concurrency;
