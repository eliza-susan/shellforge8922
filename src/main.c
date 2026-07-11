#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parse.h"
#include "ast.h"
#include "exec.h"

int main(void) {
    char  *line = NULL;         /* getline allocates/reallocs this */
    size_t cap  = 0;
    ssize_t n;
    int idx = 0;
    int ntokens;
    token_t *tokens ;
    while (1) {
        fputs("forge$ ", stdout);
        fflush(stdout);                       /* prompt out before we block on input */

        n = getline(&line, &cap, stdin);      /* returns -1 on EOF (Ctrl-D) */
        if (n == -1) { fputs("\n", stdout); break; }

        if (n > 0 && line[n-1] == '\n') line[n-1] = '\0';   /* strip newline */
        if (line[0] == '\0') continue;                       /* empty line */

        if (strcmp(line, "exit") == 0) break;
        printf("you said: %s\n", line);       /* Week 3 replaces this with parse+exec */
	tokens = lex(line, &ntokens);

        pipeline_t *p = parse_pipeline(tokens,&idx,ntokens);
        idx = 0 ;
        dump_ast(p);
        execute_pipeline(p);
    }
    free(line);
    return 0;
}


