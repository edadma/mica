/* __yalibc_dlerr: the message of the last dlopen, dlsym or dlclose that failed and that dlerror has
   not yet given (docs/libc.md § Databases and loading), a null pointer where there is none. Its
   address is the handle dlopen answers for the running image, the one object there is. */
const char *__yalibc_dlerr;
