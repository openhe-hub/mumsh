// parser.c
#include <stdio.h>
#include <string.h>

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

int parse_command_line(char *line, command_t *cmd) {
    // 1. reset command_t
    cmd->input_file = NULL;
    cmd->output_file = NULL;
    cmd->append = 0;
    for (int i = 0; i < MAX_ARGS; i++) {
        cmd->argv[i] = NULL;
    }

    // if null, return 0
    if (line == NULL || *line == '\0') {
        return 0;
    }

    // 2. split line into tokens
    char *token = NULL;
    int argc = 0;
    // FSM
    enum { STATE_NORMAL, STATE_IN_REDIR, STATE_OUT_REDIR, STATE_APPEND_REDIR } state = STATE_NORMAL;

    token = strtok(line, " \t");
    while (token != NULL) {
        switch (state) {
            case STATE_NORMAL:
                if (strcmp(token, "<") == 0) {
                    state = STATE_IN_REDIR;
                } else if (strcmp(token, ">") == 0) {
                    state = STATE_OUT_REDIR;
                } else if (strcmp(token, ">>") == 0) {
                    state = STATE_APPEND_REDIR;
                } else {
                    if (argc < MAX_ARGS - 1) {
                        cmd->argv[argc++] = token;
                    }
                }
                break;

            case STATE_IN_REDIR:
                cmd->input_file = token;
                state = STATE_NORMAL; // normal state
                break;

            case STATE_OUT_REDIR:
                cmd->output_file = token;
                cmd->append = 0; // cover state
                state = STATE_NORMAL;
                break;

            case STATE_APPEND_REDIR:
                cmd->output_file = token;
                cmd->append = 1; // append state
                state = STATE_NORMAL;
                break;
        }
        token = strtok(NULL, " \t");
    }

    // 3. check analysis state
    if (state != STATE_NORMAL) {
        fprintf(stderr, "mumsh: syntax error near unexpected token `newline'\n");
        return 0;
    }
    
    if (argc == 0) {
        return 0;
    }

    // 4. add NULL to argv
    // execvp requires ending with NULL
    cmd->argv[argc] = NULL;
    
    return 1; // success
}
