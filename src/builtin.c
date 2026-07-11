#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>

#include "builtin.h"

/*----------------------------------------------------*/
/* Built-in command implementations                   */
/*----------------------------------------------------*/

int bi_cd(command_t *cmd)
{
    if (cmd->argc < 2)
    {
        fprintf(stderr, "cd: missing operand\n");
        return -1;
    }

    if (chdir(cmd->argv[1]) != 0)
    {
        perror("cd");
        return -1;
    }

    return 0;
}

int bi_pwd(command_t *cmd)
{
    (void)cmd;

    char cwd[PATH_MAX];

    if (getcwd(cwd, sizeof(cwd)) == NULL)
    {
        perror("pwd");
        return -1;
    }

    printf("%s\n", cwd);

    return 0;
}

int bi_exit(command_t *cmd)
{
    (void)cmd;

    exit(0);

    return 0;
}

/*----------------------------------------------------*/
/* Built-in table                                     */
/*----------------------------------------------------*/

static builtin_entry_t builtins[] =
{
    { "cd",   bi_cd  },
    { "pwd",  bi_pwd },
    { "exit", bi_exit },

    { NULL, NULL }
};

/*----------------------------------------------------*/
/* Dispatcher                                         */
/*----------------------------------------------------*/


int run_builtin(command_t *cmd)
{
    if (cmd == NULL || cmd->argc == 0)
        return -1;

    for (int i = 0; builtins[i].name != NULL; i++)
    {
        if (strcmp(cmd->argv[0], builtins[i].name) == 0)
        {
            return builtins[i].fn(cmd);
        }
    }

    return -1;   /* not a built-in */
}
