/* POSIX.1-2024's libintl.h: message catalogs by text domain.
   yalibc finds no catalog, so each gettext function answers the message it was given — msgid, or
   msgid_plural where n is not 1 — and the domain functions keep and answer the names they are given.
   The six functions ending _l take a locale object, which is always the "C" locale's, and answer
   what the function without the _l answers. Each function is its own member. */
#ifndef _LIBINTL_H
#define _LIBINTL_H

#ifndef __YALIBC_LOCALE_T
#define __YALIBC_LOCALE_T
typedef struct __yalibc_locale *locale_t;
#endif

char *gettext(const char *msgid);
char *dgettext(const char *domainname, const char *msgid);
char *dcgettext(const char *domainname, const char *msgid, int category);
char *ngettext(const char *msgid, const char *msgid_plural, unsigned long n);
char *dngettext(const char *domainname, const char *msgid, const char *msgid_plural, unsigned long n);
char *dcngettext(const char *domainname, const char *msgid, const char *msgid_plural, unsigned long n, int category);
char *gettext_l(const char *msgid, locale_t locale);
char *dgettext_l(const char *domainname, const char *msgid, locale_t locale);
char *dcgettext_l(const char *domainname, const char *msgid, int category, locale_t locale);
char *ngettext_l(const char *msgid, const char *msgid_plural, unsigned long n, locale_t locale);
char *dngettext_l(const char *domainname, const char *msgid, const char *msgid_plural, unsigned long n, locale_t locale);
char *dcngettext_l(const char *domainname, const char *msgid, const char *msgid_plural, unsigned long n, int category,
                   locale_t locale);
char *textdomain(const char *domainname);
char *bindtextdomain(const char *domainname, const char *dirname);
char *bind_textdomain_codeset(const char *domainname, const char *codeset);

#endif
