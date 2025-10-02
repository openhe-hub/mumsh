// execute.h
#ifndef EXECUTE_H
#define EXECUTE_H

#include "mumsh.h"

#define CMD_NOT_FOUND_CODE 127

void handle_redirection(command_t *cmd);

void execute_pipeline(command_t *cmds, int num_cmds);

#endif
