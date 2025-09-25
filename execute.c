// execute.c
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

#include "mumsh.h"
#include "execute.h"
#include "builtins.h"
#include "parser.h"

void handle_redirection(command_t *cmd) {
    // 1. handle redirection for input
    if (cmd->input_file != NULL){
        int fd_in = open(cmd->input_file, O_RDONLY);
        if (fd_in == -1) {
            perror(cmd->input_file);
            exit(EXIT_FAILURE);
        }

        if (dup2(fd_in, STDIN_FILENO) == -1) {
            perror("dup2 for input");
            exit(EXIT_FAILURE);
        }
        close(fd_in);
    }

    // 2. handle redirection for output
    if (cmd->output_file !=NULL){
        int flags = O_WRONLY | O_CREAT;
        if (cmd->append) {
            flags |= O_APPEND;
        }else{
            flags |= O_TRUNC;
        }
        // file code: 0644: owner(rw-), group(r--), others(r--)
        int fd_out = open(cmd->output_file, flags, 0644);
        if (fd_out == -1){
            perror(cmd->output_file);
            exit(EXIT_FAILURE);
        }
        if (dup2(fd_out, STDOUT_FILENO) == -1){
            perror("dup2 for output");
            exit(EXIT_FAILURE);
        }
        close(fd_out);
    }
}

void execute_pipeline(command_t *cmds, int num_cmds) {
    if (num_cmds == 0 || cmds[0].argv[0] == NULL) {
        return;
    }

    // check is builtin cmd
    if (num_cmds == 1 && is_builtin_command(cmds[0].argv[0])) {
        handle_builtin_command(&cmds[0]);
        return;
    }

    // exec other cmd
    pid_t pid = fork();
    if(pid < 0){
        perror("fork");
        return;
    }

    if(pid == 0){
        // redirection
        handle_redirection(&cmds[0]);

        // exec
        execvp(cmds[0].argv[0], cmds[0].argv);
        fprintf(stderr, "%s: command not found\n", cmds[0].argv[0]);
        exit(CMD_NOT_FOUND_CODE);
    } else {
        int status;
        if(waitpid(pid, &status, 0) == -1){
            perror("waitpid");
        }
    }
}
