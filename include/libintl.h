/* POSIX.1-2024's libintl.h (docs/libc.md § Text and messages): message catalogs by text domain.
   yalibc finds no catalog, so each gettext function answers the message it was given — msgid, or
   msgid_plural where n is not 1 — and the domain functions keep and answer the names they are given.
   Each function is its own member of libc.b8a. */
#ifndef _LIBINTL_H
#define _LIBINTL_H

char *gettext(const char *msgid);
char *dgettext(const char *domainname, const char *msgid);
char *dcgettext(const char *domainname, const char *msgid, int category);
char *ngettext(const char *msgid, const char *msgid_plural, unsigned long n);
char *dngettext(const char *domainname, const char *msgid, const char *msgid_plural, unsigned long n);
char *dcngettext(const char *domainname, const char *msgid, const char *msgid_plural, unsigned long n, int category);
char *textdomain(const char *domainname);
char *bindtextdomain(const char *domainname, const char *dirname);
char *bind_textdomain_codeset(const char *domainname, const char *codeset);

#endif
