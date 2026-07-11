#ifndef EXEC_H
#define EXEC_H

#include "ast.h"

int run_simple(command_t *c);

int execute_pipeline(pipeline_t *p);

#endif
