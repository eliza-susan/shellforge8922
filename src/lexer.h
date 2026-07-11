

#ifndef LEXER_H
#define LEXER_H

typedef enum {
    TOK_WORD,
    TOK_PIPE,
    TOK_REDIR_IN,
    TOK_REDIR_OUT,
    TOK_APPEND,
    TOK_BACKGROUND,
    TOK_END
} token_kind_t;

typedef struct {
    token_kind_t kind;
    char *text;
} token_t;

token_t *lex(const char *line, int *ntokens);
void free_tokens(token_t *toks, int n);

#endif
