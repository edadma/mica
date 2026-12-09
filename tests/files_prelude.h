#include <errno.h>
#include <string.h>
static void show(const char *name) { FILE *f = fopen(name, "r"); int c; if (!f) { ps("(none)"); return; } while ((c = fgetc(f)) != EOF) putchar(c); fclose(f); }
static void make(const char *name, const char *text) { FILE *f = fopen(name, "w"); fputs(text, f); fclose(f); }

