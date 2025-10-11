// builtins.c
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
 
// cppcheck-suppress missingInclude
#include "mumsh.h"  // NOLINT
#include "builtins.h" // NOLINT
// cppcheck-suppress missingInclude

int is_builtin_command(const char* cmd) {
    if (cmd==NULL) return 0;
    return strcmp(cmd, "exit") == 0 || strcmp(cmd, "cd") == 0 || strcmp(cmd, "pwd") == 0;
}

void handle_builtin_command(command_t *cmd) {
    if (strcmp(cmd->argv[0], "exit") == 0) {
        printf("exit\n");
        exit(0);
    } else if (strcmp(cmd->argv[0], "cd") == 0) {
        if (cmd->argv[1] == NULL) {
            fprintf(stderr, "mumsh: cd: missing argument\n");
        } else if (chdir(cmd->argv[1]) != 0) {
            fprintf(stderr, "%s: %s\n", cmd->argv[1], strerror(errno));
        }
    } else if (strcmp(cmd->argv[0], "pwd") == 0) {
        char cwd[MAX_PATH];
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("%s\n", cwd);
        } else {
            perror("mumsh: pwd");
        }
    }
}
