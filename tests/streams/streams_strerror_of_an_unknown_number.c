// A number `errno.h` does not name — 0, a negative one, 41 between two it names, 132 one past the
// table, 255 — is "Unknown error".
#include "test.h"
#include "files_prelude.h"
int main(void) { ps(strerror(0)); nl(); ps(strerror(-1)); nl(); ps(strerror(41)); nl(); ps(strerror(132)); nl(); ps(strerror(255)); nl(); pd(strerror(2) == strerror(ENOENT)); return 0; }
