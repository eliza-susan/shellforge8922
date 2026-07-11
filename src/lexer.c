#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "lexer.h"

/*----------------------------------------------------------
 * Add one token to the dynamic token array
 *----------------------------------------------------------*/
static void add_token(token_t **tokens,
                      int *count,
                      int *capacity,
                      token_kind_t kind,
                      const char *text)
{
    if (*count >= *capacity)
    {
        *capacity = (*capacity == 0) ? 8 : (*capacity * 2);

        *tokens = realloc(*tokens,
                          sizeof(token_t) * (*capacity));

        if (*tokens == NULL)
        {
            perror("realloc");
            exit(EXIT_FAILURE);
        }
    }

    (*tokens)[*count].kind = kind;

    if (text)
        (*tokens)[*count].text = strdup(text);
    else
        (*tokens)[*count].text = NULL;

    (*count)++;
}

/*----------------------------------------------------------
 * Lexer
 *----------------------------------------------------------*/
token_t *lex(const char *line, int *ntokens)
{
    token_t *tokens = NULL;

    int count = 0;
    int capacity = 0;

    while (*line)
    {
        /* Skip whitespace */

        while (isspace((unsigned char)*line))
            line++;

        if (*line == '\0')
            break;

        /* Pipe */

        if (*line == '|')
        {
            add_token(&tokens, &count, &capacity,
                      TOK_PIPE, NULL);

            line++;
            continue;
        }

        /* Background */

        if (*line == '&')
        {
            add_token(&tokens, &count, &capacity,
                      TOK_BACKGROUND, NULL);

            line++;
            continue;
        }

        /* Input redirection */

        if (*line == '<')
        {
            add_token(&tokens, &count, &capacity,
                      TOK_REDIR_IN, NULL);

            line++;
            continue;
        }

        /* Output / Append */

        if (*line == '>')
        {
            if (*(line + 1) == '>')
            {
                add_token(&tokens, &count, &capacity,
                          TOK_APPEND, NULL);

                line += 2;
            }
            else
            {
                add_token(&tokens, &count, &capacity,
                          TOK_REDIR_OUT, NULL);

                line++;
            }

            continue;
        }

        /* Double quoted string */

        if (*line == '"')
        {
            line++;

            const char *start = line;

            while (*line && *line != '"')
                line++;

            int len = line - start;

            char *word = malloc(len + 1);

            memcpy(word, start, len);

            word[len] = '\0';

            add_token(&tokens, &count, &capacity,
                      TOK_WORD,
                      word);

            free(word);

            if (*line == '"')
                line++;

            continue;
        }

        /* Single quoted string */

        if (*line == '\'')
        {
            line++;

            const char *start = line;

            while (*line && *line != '\'')
                line++;

            int len = line - start;

            char *word = malloc(len + 1);

            memcpy(word, start, len);

            word[len] = '\0';

            add_token(&tokens, &count, &capacity,
                      TOK_WORD,
                      word);

            free(word);

            if (*line == '\'')
                line++;

            continue;
        }

        /* Normal word */

        const char *start = line;

        while (*line &&
               !isspace((unsigned char)*line) &&
               *line != '|' &&
               *line != '<' &&
               *line != '>' &&
               *line != '&')
        {
            line++;
        }

        int len = line - start;

        char *word = malloc(len + 1);

        memcpy(word, start, len);

        word[len] = '\0';

        add_token(&tokens, &count, &capacity,
                  TOK_WORD,
                  word);

        free(word);
    }

    /* End token */

    add_token(&tokens,
              &count,
              &capacity,
              TOK_END,
              NULL);

    *ntokens = count;

    return tokens;
}

/*----------------------------------------------------------
 * Free token array
 *----------------------------------------------------------*/
void free_tokens(token_t *tokens, int ntokens)
{
    if (tokens == NULL)
        return;

    for (int i = 0; i < ntokens; i++)
    {
        free(tokens[i].text);
    }

    free(tokens);
}
