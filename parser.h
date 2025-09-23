// parser.h
#ifndef PARSER_H
#define PARSER_H

#include "mumsh.h" // 获得 command_t 的定义

int read_command_line(char *line);
int parse_command_line(char *line, command_t *cmd); // 返回解析出的命令数量(为管道做准备)

#endif