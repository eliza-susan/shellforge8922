#include <stdlib.h>
#include <stdio.h>
#include "ast.h"

pipeline_t *new_pipeline(void)
{
    pipeline_t *p=malloc(sizeof(pipeline_t));

    p->cmds=NULL;

    p->ncmd=0;

    return p;
}

void pipe_push(pipeline_t *p,
               command_t cmd)
{
    p->cmds=realloc(p->cmds,
                    sizeof(command_t)*(p->ncmd+1));

    p->cmds[p->ncmd]=cmd;

    p->ncmd++;
}

void free_pipeline(pipeline_t *p)
{
    if(!p) return;

    free(p->cmds);

    free(p);
}
void dump_ast(pipeline_t *p)
{
    if (p == NULL)
    {
        printf("Parse failed.\n");
        return;
    }

    printf("pipeline (%d command%s)\n",
           p->ncmd,
           p->ncmd == 1 ? "" : "s");

    for (int i = 0; i < p->ncmd; i++)
    {
        command_t *cmd = &p->cmds[i];

        printf("  cmd[%d] argv=[", i);

        for (int j = 0; j < cmd->argc; j++)
        {
            printf("%s", cmd->argv[j]);

            if (j < cmd->argc - 1)
                printf(", ");
        }

        printf("]");

       for (int r = 0; r < cmd->nredir; r++)
{
    printf(" redir=[");

    switch (cmd->redirs[r].kind)
    {
        case R_IN:
            printf("IN");
            break;

        case R_OUT:
            printf("OUT");
            break;

        case R_APPEND:
            printf("APPEND");
            break;
	case R_ERR:
    printf("ERR");
    break;
    }

    printf(" -> %s]",
           cmd->redirs[r].target);
} 
}
}
