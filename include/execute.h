// execute.h
#ifndef INCLUDE_EXECUTE_H_
#define INCLUDE_EXECUTE_H_

// cppcheck-suppress missingInclude
#include "mumsh.h" // NOLINT
// cppcheck-suppress missingInclude

#define CMD_NOT_FOUND_CODE 127

void handle_redirection(command_t *cmd);

void execute_pipeline(command_t *cmds, int num_cmds);

#endif  // INCLUDE_EXECUTE_H_
