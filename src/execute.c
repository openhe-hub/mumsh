// execute.c
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

#ifndef __CPPCHECK__ 
#include "mumsh.h"    // cppcheck-suppress missingInclude NOLINT
#include "execute.h"  // cppcheck-suppress missingInclude NOLINT
#include "builtins.h" // cppcheck-suppress missingInclude NOLINT
#endif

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
            fprintf(stderr, "%s: Permission denied\n", cmd->output_file);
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
    if (num_cmds == 0) return;

    // 1. exit
    if (strcmp(cmds[0].argv[0], "exit") == 0) {
        handle_builtin_command(&cmds[0]); 
        return;
    }
    // 2. cd 
    if (num_cmds == 1 && strcmp(cmds[0].argv[0], "cd") == 0) {
        handle_builtin_command(&cmds[0]);
        return; 
    }

    int num_pipes = num_cmds - 1;
    int pipe_fds[MAX_NUM_PIPE][2]; 
    pid_t pids[MAX_NUM_PIPE];

    for (int i = 0; i < num_pipes; i++) {
        if (pipe(pipe_fds[i]) == -1) {
            perror("pipe");
            return;
        }
    }

    // 2. child processes loop
    for (int i = 0; i < num_cmds; i++) {
        pids[i] = fork();
        if (pids[i] < 0) {
            perror("fork");
            return;
        }

        if (pids[i] == 0) { 
            signal(SIGINT, SIG_DFL); 
            
            // a. redirect input
            if (i > 0) {
                dup2(pipe_fds[i - 1][0], STDIN_FILENO);
            }

            // b. redirect output
            if (i < num_cmds - 1) {
                dup2(pipe_fds[i][1], STDOUT_FILENO);
            }
            
            // c. close pipe
            for (int j = 0; j < num_pipes; j++) {
                close(pipe_fds[j][0]);
                close(pipe_fds[j][1]);
            }

            // d. handle io redirection
            handle_redirection(&cmds[i]);

            // e. exec cmds
            // builtin cmds
            if (is_builtin_command(cmds[i].argv[0])) {
                handle_builtin_command(&cmds[i]);
                exit(EXIT_SUCCESS); 
            } else {
                // external cmds
                execvp(cmds[i].argv[0], cmds[i].argv);
                if (errno == ENOENT) {
                    fprintf(stderr, "%s: command not found\n", cmds[i].argv[0]);
                } else {
                    perror(cmds[i].argv[0]);
                }
                exit(EXIT_FAILURE);
            }
        }
    }

    // father process, close pipes
    for (int i = 0; i < num_pipes; i++) {
        close(pipe_fds[i][0]);
        close(pipe_fds[i][1]);
    }

    // wait all child processed ending
    for (int i = 0; i < num_cmds; i++) {
        waitpid(pids[i], NULL, 0);
    }
}
