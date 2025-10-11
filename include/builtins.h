// builtins.h
#ifndef INCLUDE_BUILTINS_H_
#define INCLUDE_BUILTINS_H_


#include "mumsh.h" // cppcheck-suppress missingInclude NOLINT

int is_builtin_command(const char* cmd);
void handle_builtin_command(command_t *cmd);

#endif  // INCLUDE_BUILTINS_H_
