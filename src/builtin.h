#ifndef BUILTIN_H
#define BUILTIN_H

#include "ast.h"

typedef int (*builtin_fn)(command_t *);

typedef struct
{
    const char *name;
    builtin_fn fn;
} builtin_entry_t;

/* Built-in commands */

int bi_cd(command_t *cmd);
int bi_pwd(command_t *cmd);
int bi_exit(command_t *cmd);

/* Dispatcher */

int run_builtin(command_t *cmd);

#endif
