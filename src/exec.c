#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "ast.h"

/*------------------------------------------------------------*/
/* Apply redirections                                          */
/*------------------------------------------------------------*/

static void apply_redirections(command_t *cmd)
{
    for (int i = 0; i < cmd->nredir; i++)
    {
        int fd;

        switch (cmd->redirs[i].kind)
        {
        case R_IN:

            fd = open(cmd->redirs[i].target, O_RDONLY);

            if (fd < 0)
            {
                perror(cmd->redirs[i].target);
                exit(EXIT_FAILURE);
            }

            dup2(fd, STDIN_FILENO);
            close(fd);

            break;

        case R_OUT:

            fd = open(cmd->redirs[i].target,
                      O_WRONLY | O_CREAT | O_TRUNC,
                      0644);

            if (fd < 0)
            {
                perror(cmd->redirs[i].target);
                exit(EXIT_FAILURE);
            }

            dup2(fd, STDOUT_FILENO);
            close(fd);

            break;

        case R_APPEND:

            fd = open(cmd->redirs[i].target,
                      O_WRONLY | O_CREAT | O_APPEND,
                      0644);

            if (fd < 0)
            {
                perror(cmd->redirs[i].target);
                exit(EXIT_FAILURE);
            }

            dup2(fd, STDOUT_FILENO);
            close(fd);

            break;

        default:
            break;
        }
    }
}

/*------------------------------------------------------------*/
/* Execute pipeline                                             */
/*------------------------------------------------------------*/

int execute_pipeline(pipeline_t *pl)
{
    int prev_read = -1;

    pid_t pids[64];

    int n = pl->ncmd;

    for (int i = 0; i < n; i++)
    {
        int fd[2];

        int last = (i == n - 1);

        if (!last)
        {
            if (pipe(fd) < 0)
            {
                perror("pipe");
                return -1;
            }
        }

        pids[i] = fork();

        if (pids[i] < 0)
        {
            perror("fork");
            return -1;
        }

        if (pids[i] == 0)
        {
            /* ---------- Child ---------- */

            if (prev_read != -1)
            {
                dup2(prev_read, STDIN_FILENO);
                close(prev_read);
            }

            if (!last)
            {
                dup2(fd[1], STDOUT_FILENO);

                close(fd[0]);
                close(fd[1]);
            }

            apply_redirections(&pl->cmds[i]);

            execvp(pl->cmds[i].argv[0],
                   pl->cmds[i].argv);

            perror(pl->cmds[i].argv[0]);

            exit(127);
        }

        /* ---------- Parent ---------- */

        if (prev_read != -1)
            close(prev_read);

        if (!last)
        {
            close(fd[1]);

            prev_read = fd[0];
        }
    }

    if (prev_read != -1)
        close(prev_read);

    /* Wait for all children */

    for (int i = 0; i < n; i++)
    {
        waitpid(pids[i], NULL, 0);
    }

    return 0;
}
