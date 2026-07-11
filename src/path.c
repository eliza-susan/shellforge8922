#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>

#include "path.h"

char *find_executable(const char *cmd)
{
    /* Already contains '/' ? */
    if (strchr(cmd, '/'))
    {
        if (access(cmd, X_OK) == 0)
            return strdup(cmd);

        return NULL;
    }

    char *env = getenv("PATH");

    if (env == NULL)
        return NULL;

    char *paths = strdup(env);

    if (paths == NULL)
        return NULL;

    char *save = NULL;

    for (char *dir = strtok_r(paths, ":", &save);
         dir != NULL;
         dir = strtok_r(NULL, ":", &save))
    {
        char full[PATH_MAX];

        snprintf(full,
                 sizeof(full),
                 "%s/%s",
                 dir,
                 cmd);

        if (access(full, X_OK) == 0)
        {
            free(paths);
            return strdup(full);
        }
    }

    free(paths);

    return NULL;
}
