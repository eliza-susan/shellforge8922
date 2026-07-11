#define _POSIX_C_SOURCE 200809
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parse.h"

#include "lexer.h"
#include "ast.h"
/* pipeline = command { "|" command } */
pipeline_t *parse_pipeline(token_t *toks, int *i, int n) {
    pipeline_t *p = new_pipeline();
    pipe_push(p, parse_command(toks, i, n));       /* first command */
    while (*i < n && toks[*i].kind == TOK_PIPE) {
        (*i)++;                                     /* consume '|' */
        if (*i >= n) return parse_error("expected command after '|'");
        pipe_push(p, parse_command(toks, i, n));    /* recurse structurally */
    }
    return p;
}

command_t parse_command(token_t *toks, int *i, int n)
{
    command_t cmd;

    cmd.argv = NULL;
    cmd.argc = 0;
    cmd.redirs = NULL;
    cmd.nredir = 0;

    while (*i < n )
	{
     if( toks[*i].kind == TOK_WORD)
    {
        cmd.argv = realloc(cmd.argv,
                           sizeof(char *) * (cmd.argc + 2));

        cmd.argv[cmd.argc] = strdup(toks[*i].text);

        cmd.argc++;

        cmd.argv[cmd.argc] = NULL;

        (*i)++;
    }
     else 
	if (toks[*i].kind == TOK_REDIR_OUT)
    	{
        (*i)++;

        if (*i >= n)
            return cmd;

        cmd.redirs = realloc(cmd.redirs,
                             sizeof(redir_t) * (cmd.nredir + 1));

        cmd.redirs[cmd.nredir].kind = R_OUT;

        cmd.redirs[cmd.nredir].target =
            strdup(toks[*i].text);

        cmd.nredir++;

        (*i)++;
    	}

    else
        break;
	}

return cmd;
}

pipeline_t *parse_error(const char *msg)
{
    fprintf(stderr, "Parse Error: %s\n", msg);
    return NULL;
}
