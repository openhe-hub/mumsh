// builtins.h
#ifndef BUILTINS_H
#define BUILTINS_H

#include "mumsh.h"

int is_builtin_command(const char* cmd);
void handle_builtin_command(command_t *cmd);

#endif
