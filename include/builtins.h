// builtins.h
#ifndef INCLUDE_BUILTINS_H_
#define INCLUDE_BUILTINS_H_

#ifndef __CPPCHECK__ 
#include "mumsh.h" // cppcheck-suppress missingInclude NOLINT
#endif

int is_builtin_command(const char* cmd);
void handle_builtin_command(command_t *cmd);

#endif  // INCLUDE_BUILTINS_H_
