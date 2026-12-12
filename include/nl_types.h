/* POSIX.1-2024's nl_types.h: message catalogs by descriptor.
   yalibc opens none: catopen fails, so no descriptor is ever valid, and catgets answers the default
   string it is given. Each function is its own member. */
#ifndef _NL_TYPES_H
#define _NL_TYPES_H

typedef int nl_catd;

#ifndef __YALIBC_NL_ITEM
#define __YALIBC_NL_ITEM
typedef int nl_item;
#endif

#define NL_SETD 1
#define NL_CAT_LOCALE 1

nl_catd catopen(const char *name, int oflag);
char *catgets(nl_catd catd, int set_id, int msg_id, const char *s);
int catclose(nl_catd catd);

#endif
