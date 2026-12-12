/* What bindtextdomain and bind_textdomain_codeset share: the names bound to each text domain, kept
   in memory from malloc for the life of the program. */
#ifndef __YALIBC_LIBINTL_H
#define __YALIBC_LIBINTL_H

/* A text domain's bindings: its name, the directory of its catalogs and the codeset of its messages,
   each a copy, the last two null pointers until bound. */
struct __yalibc_binding {
    struct __yalibc_binding *next;
    char *domain;
    char *names[2];
};

#define __YALIBC_BINDING_DIR 0
#define __YALIBC_BINDING_CODESET 1

/* Binds a copy of `name` to the text domain `domainname` as its directory or its codeset (`which`),
   in place of the one bound before, and answers the copy; a null `name` answers what is bound, a
   null pointer where nothing is. A null or empty domainname answers a null pointer with nothing
   done, and so, with errno ENOMEM, does a binding the heap has no room for, the old one kept. */
char *__yalibc_bind(const char *domainname, const char *name, int which);

#endif
