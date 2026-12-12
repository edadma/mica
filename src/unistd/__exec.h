/* What the exec functions share. */
#ifndef __YALIBC_EXEC_H
#define __YALIBC_EXEC_H

/* Why the file at path cannot become the process's program, nothing here loading one: -1 with errno
   stat's for a file it does not find (ENOENT for a missing file or an empty path, the port's
   refusals), EACCES for a directory, no file but a regular one being of a type that is executed,
   and ENOEXEC for a regular file, no format of program being recognised. */
int __yalibc_exec(const char *path);

#endif
