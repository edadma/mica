/* The table of thread-specific data the pthread_key_ functions, pthread_getspecific and
   pthread_setspecific share: no key exists and every value is null. */
#include "__pthread.h"

struct __yalibc_pthread_key_table __yalibc_pthread_keys;
