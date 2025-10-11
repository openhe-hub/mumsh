// mumsh.h
#ifndef INCLUDE_MUMSH_H_
#define INCLUDE_MUMSH_H_

// --- global const ---
#define MAX_LINE 1024
#define MAX_ARGS 64
#define MAX_CMDS 16
#define MAX_PATH 1024
#define MAX_NUM_PIPE 64
#define PROMPT "mumsh $ "

// --- structure ---
typedef struct {
    char *argv[MAX_ARGS];   
    char *input_file;       
    char *output_file;      
    int append;             
} command_t;

#endif // INCLUDE_EXECUTE_H_
