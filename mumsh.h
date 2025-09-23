// mumsh.h
#ifndef MUMSH_H
#define MUMSH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

// --- global const ---
#define MAX_LINE 1024
#define MAX_ARGS 64
#define PROMPT "mumsh $ "

// --- structure ---
typedef struct {
    char *argv[MAX_ARGS];   
    char *input_file;       
    char *output_file;      
    int append;             
} command_t;

#include "parser.h"
#include "execute.h"
#include "builtins.h"

#endif
