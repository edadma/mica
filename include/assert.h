/* Diagnostics (C99 §7.2, docs/libc.md § Diagnostics). Every inclusion defines assert afresh by the
   NDEBUG of that point, so this header has no include guard. A failing assertion is one call of
   __yalibc_assert, which writes "file:line: function: assertion failed: expression" and a newline on
   stderr and calls abort. A program read as C11 or later also has static_assert, the keyword
   _Static_assert (C11 §7.2p3), whatever NDEBUG says. */
#undef assert

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#undef static_assert
#define static_assert _Static_assert
#endif

#ifdef NDEBUG
#define assert(ignore) ((void)0)
#else
void __yalibc_assert(const char *expr, const char *file, int line, const char *func);
#define assert(expr) ((expr) ? (void)0 : __yalibc_assert(#expr, __FILE__, __LINE__, __func__))
#endif
