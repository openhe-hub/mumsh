// mumsh.h
#ifndef MUMSH_H
#define MUMSH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

// --- 全局常量 ---
#define MAX_LINE 1024
#define MAX_ARGS 64
#define PROMPT "mumsh $ "

// --- 核心数据结构 ---
// 用一个结构体来清晰地表示一条简单命令
typedef struct {
    char *argv[MAX_ARGS];   // 命令和参数，以NULL结尾
    char *input_file;       // 输入重定向的文件名
    char *output_file;      // 输出重定向的文件名
    int append;             // 是否是追加模式 (1 for >>, 0 for >)
} command_t;

// --- 包含其他模块的接口 ---
// 这样其他.c文件只需要 #include "mumsh.h" 即可
#include "parser.h"
#include "execute.h"
#include "builtins.h"

#endif