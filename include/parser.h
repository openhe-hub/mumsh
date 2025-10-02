// parser.h
#ifndef PARSER_H
#define PARSER_H

#include "mumsh.h"

int read_command_line(char *line);
int parse_command_line(char *line, command_t *cmds);
void preprocess_line(const char *input, char *output);

#endif
