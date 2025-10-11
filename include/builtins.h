// builtins.h
#ifndef INCLUDE_BUILTINS_H_
#define INCLUDE_BUILTINS_H_

// cppcheck-suppress missingInclude
#include "mumsh.h" // NOLINT
// cppcheck-suppress missingInclude

int is_builtin_command(const char* cmd);
void handle_builtin_command(command_t *cmd);

#endif  // INCLUDE_BUILTINS_H_
