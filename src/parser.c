// parser.c
#define _GNU_SOURCE

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "mumsh.h"
#include "parser.h"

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

    char *token = NULL;
    int argc = 0;
    enum { STATE_NORMAL, STATE_IN_REDIR, STATE_OUT_REDIR, STATE_APPEND_REDIR } state = STATE_NORMAL;
    
    char *saveptr = NULL; 
    token = strtok_r(command_str, " \t", &saveptr);
    while (token != NULL) {
        switch (state) {
            case STATE_NORMAL:
                if (strcmp(token, "<") == 0) {
                    if (cmd->input_file != NULL) {
                        fprintf(stderr, "error: duplicated input redirection\n");
                        return 0;
                    }
                    state = STATE_IN_REDIR;
                } else if (strcmp(token, ">") == 0) {
                    if (cmd->output_file != NULL) {
                        fprintf(stderr, "error: duplicated output redirection\n");
                        return 0;
                    }
                    state = STATE_OUT_REDIR;
                } else if (strcmp(token, ">>") == 0) {
                    if (cmd->output_file != NULL) {
                        fprintf(stderr, "error: duplicated output redirection\n");
                        return 0;
                    }
                    state = STATE_APPEND_REDIR;
                } else if (argc < MAX_ARGS - 1) {
                    cmd->argv[argc++] = token;
                }
                break;
            case STATE_IN_REDIR:
                cmd->input_file = token; state = STATE_NORMAL; break;
            case STATE_OUT_REDIR:
                cmd->output_file = token; cmd->append = 0; state = STATE_NORMAL; break;
            case STATE_APPEND_REDIR:
                cmd->output_file = token; cmd->append = 1; state = STATE_NORMAL; break;
        }
        token = strtok_r(NULL, " \t", &saveptr);
    }

    if (state != STATE_NORMAL) {
        fprintf(stderr, "mumsh: syntax error near unexpected token `newline'\n");
        return 0;
    }
    return (argc > 0);
}




int parse_command_line(char *line, command_t *cmds) {
    char *line_ptr = line;
    char *command_str = NULL;
    int num_cmds = 0;
    int is_empty_input = 1;

    for (int i = 0; line[i]; i++) {
        if (!isspace((unsigned char)line[i])) {
            is_empty_input = 0;
            break;
        }
    }

    if (is_empty_input) {
        return 0;
    }

    while ((command_str = strsep(&line_ptr, "|")) != NULL && num_cmds < MAX_CMDS) {
        if (parse_single_command(command_str, &cmds[num_cmds])) {
            if (num_cmds > 0 && cmds[num_cmds].input_file != NULL) {
                fprintf(stderr, "error: duplicated input redirection\n");
                return 0;
            }
            num_cmds++;
        } else {
            char *p = command_str;
            while (*p && isspace((unsigned char)*p)) p++;
            if (*p == '\0' || *p == '<' || *p == '>') {
                fprintf(stderr, "error: missing program\n");
            } else {
                fprintf(stderr, "mumsh: syntax error near unexpected token `|'\n");
            }
            return 0;
        }
    }

    if (num_cmds == 0) {
        fprintf(stderr, "error: missing program\n");
        return 0;
    }

    return num_cmds;
}
