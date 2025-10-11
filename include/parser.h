// parser.h
#ifndef INCLUDE_PARSER_H_
#define INCLUDE_PARSER_H_

#include "mumsh.h" // cppcheck-suppress missingInclude NOLINT

int read_command_line(char *line);
int parse_command_line(char *line, command_t *cmds);
void preprocess_line(const char *input, char *output);

#endif  // INCLUDE_PARSER_H_
