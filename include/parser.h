// parser.h
#ifndef INCLUDE_PARSER_H_
#define INCLUDE_PARSER_H_

// cppcheck-suppress missingInclude
#include "mumsh.h" // NOLINT
// cppcheck-suppress missingInclude

int read_command_line(char *line);
int parse_command_line(char *line, command_t *cmds);
void preprocess_line(const char *input, char *output);

#endif  // INCLUDE_PARSER_H_
