#ifndef AST_H
#define AST_H

typedef enum
{
    R_IN,
    R_OUT,
    R_APPEND,
    R_ERR

} redir_kind;

typedef struct
{
    redir_kind kind;
    char *target;

} redir_t;

typedef struct
{
    char **argv;

    int argc;

    redir_t *redirs;

    int nredir;

} command_t;

typedef struct
{
    command_t *cmds;

    int ncmd;

} pipeline_t;

pipeline_t *new_pipeline(void);

void pipe_push(pipeline_t *p,
               command_t cmd);

void free_pipeline(pipeline_t *p);
void dump_ast(pipeline_t *p);
#endif

