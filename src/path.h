#ifndef PATH_H
#define PATH_H

/* Returns a newly allocated full path to the executable,
 * or NULL if not found.
 */
char *find_executable(const char *cmd);

#endif
