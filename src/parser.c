// parser.c
#define _GNU_SOURCE

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#ifndef __CPPCHECK__ 
#include "mumsh.h"    // cppcheck-suppress missingInclude NOLINT
#include "parser.h"   // cppcheck-suppress missingInclude NOLINT
#endif

int read_command_line(char *line) {
    if(fgets(line, MAX_LINE, stdin) == NULL) {
        if(feof(stdin)) {
            return -1; // EOF
        } else {
            perror("fgets");
            return -1; // read err
        }
    }
    line[strcspn(line, "\n")] = '\0';
    return 0;
}

void preprocess_line(const char *input, char *output) {
    int i = 0;
    int j = 0;

    while (input[i] != '\0' && j < MAX_LINE - 2) { // size for potential space & \0
        // special ch
        if (input[i] == '<' || input[i] == '>' || input[i] == '|') {
            // add space before special ch
            if (j > 0 && output[j - 1] != ' ') {
                output[j++] = ' ';
            }
            
            // copy
            output[j++] = input[i];
            
            // special check >> <<
            if (input[i] == '>' && input[i + 1] == '>') {
                output[j++] = input[++i]; 
            }

            // add space after special ch
            if (input[i + 1] != ' ' && input[i + 1] != '\0') {
                output[j++] = ' ';
            }
        } else {
            // normal ch
            output[j++] = input[i];
        }
        i++;
    }
    output[j] = '\0'; 
}

static int parse_single_command(char *command_str, command_t *cmd) {
    cmd->input_file = NULL;
    cmd->output_file = NULL;
    cmd->append = 0;
    for (int i = 0; i < MAX_ARGS; i++) cmd->argv[i] = NULL;

    if (command_str == NULL || *command_str == '\0') return 0;

    char *temp_argv[MAX_ARGS];
    int temp_argc = 0;
    char *p = command_str;

    while (*p && temp_argc < MAX_ARGS - 1) {
        while (*p && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') break;

        temp_argv[temp_argc++] = p;

        while (*p && !isspace((unsigned char)*p)) {
            if (*p == '\'' || *p == '"') {
                char quote = *p;
                p++;
                while (*p && *p != quote) {
                    p++;
                }
                if (*p) p++;
            } else {
                p++;
            }
        }

        if (*p) {
            *p = '\0';
            p++;
        }
    }
    temp_argv[temp_argc] = NULL;

    for (int i = 0; i < temp_argc; i++) {
        char *read_ptr = temp_argv[i];
        char *write_ptr = temp_argv[i];
        while (*read_ptr) {
            if (*read_ptr == '\'' || *read_ptr == '"') {
                char quote = *read_ptr;
                read_ptr++;
                while (*read_ptr && *read_ptr != quote) {
                    *write_ptr++ = *read_ptr++;
                }
                if (*read_ptr) read_ptr++;
            } else {
                *write_ptr++ = *read_ptr++;
            }
        }
        *write_ptr = '\0';
    }

    int argc = 0;
    for (int i = 0; i < temp_argc; i++) {
        if (strcmp(temp_argv[i], "<") == 0) {
            if (cmd->input_file != NULL) {
                fprintf(stderr, "error: duplicated input redirection\n");
                return -1;
            }
            i++;
            if (i >= temp_argc) {
                fprintf(stderr, "syntax error near unexpected token `|'\n");
                return -1;
            }
            if (strcmp(temp_argv[i], "<") == 0 || strcmp(temp_argv[i], ">") == 0 || 
                strcmp(temp_argv[i], ">>") == 0 || strcmp(temp_argv[i], "|") == 0) {
                fprintf(stderr, "syntax error near unexpected token `%s'\n", temp_argv[i]);
                return -1;
            }
            cmd->input_file = temp_argv[i];
        } else if (strcmp(temp_argv[i], ">") == 0) {
            if (cmd->output_file != NULL) {
                fprintf(stderr, "error: duplicated output redirection\n");
                return -1;
            }
            i++;
            if (i >= temp_argc) {
                fprintf(stderr, "syntax error near unexpected token `|'\n");
                return -1;
            }
            if (strcmp(temp_argv[i], "<") == 0 || strcmp(temp_argv[i], ">") == 0 || 
                strcmp(temp_argv[i], ">>") == 0 || strcmp(temp_argv[i], "|") == 0) {
                fprintf(stderr, "syntax error near unexpected token `%s'\n", temp_argv[i]);
                return -1;
            }
            cmd->output_file = temp_argv[i];
            cmd->append = 0;
        } else if (strcmp(temp_argv[i], ">>") == 0) {
            if (cmd->output_file != NULL) {
                fprintf(stderr, "error: duplicated output redirection\n");
                return -1;
            }
            i++;
            if (i >= temp_argc) {
                fprintf(stderr, "syntax error near unexpected token `|'\n");
                return -1;
            }
            if (strcmp(temp_argv[i], "<") == 0 || strcmp(temp_argv[i], ">") == 0 || 
                strcmp(temp_argv[i], ">>") == 0 || strcmp(temp_argv[i], "|") == 0) {
                fprintf(stderr, "syntax error near unexpected token `%s'\n", temp_argv[i]);
                return -1;
            }
            cmd->output_file = temp_argv[i];
            cmd->append = 1;
        } else {
            cmd->argv[argc++] = temp_argv[i];
        }
    }
    cmd->argv[argc] = NULL;

    return (argc > 0);
}


int parse_command_line(char *line, command_t *cmds) {
    char *line_ptr = line;
    char *command_str = NULL;
    int num_cmds = 0;

    while ((command_str = strsep(&line_ptr, "|")) != NULL && num_cmds < MAX_CMDS) {
        int result = parse_single_command(command_str, &cmds[num_cmds]);

        if (result > 0) { // Command parsed successfully
            if (num_cmds > 0 && cmds[num_cmds].input_file != NULL) {
                fprintf(stderr, "error: duplicated input redirection\n");
                return 0;
            }
            if (cmds[num_cmds].output_file != NULL && line_ptr != NULL) {
                fprintf(stderr, "error: duplicated output redirection\n");
                return 0;
            }
            num_cmds++;
        } else if (result == 0) { // Empty command segment
            fprintf(stderr, "error: missing program\n");
            return 0;
        } else { // Syntax error found by parse_single_command
            return 0; // Error message already printed
        }
    }
    return num_cmds;
}
