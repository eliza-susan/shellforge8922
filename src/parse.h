#ifndef PARSE_H
#define PARSE_H

#include "lexer.h"
#include "ast.h"

pipeline_t *parse_pipeline(token_t *toks, int *i, int n);

command_t parse_command(token_t *toks, int *i, int n);

pipeline_t *parse_error(const char *msg);

#endif
