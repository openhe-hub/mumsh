// main.c
#include <stdio.h>
#include <signal.h>

#include "mumsh.h"
#include "parser.h"
#include "execute.h"

void handle_sigint(int sig) {
    (void)sig;
    printf("\n%s", PROMPT);
    fflush(stdout);
}

int main(void) {
    char line[MAX_LINE];
    char processed_line[MAX_LINE];
    command_t cmds[MAX_CMDS];

    // ignore ctrl c
    signal(SIGINT, handle_sigint); 

    while (1) {
        printf(PROMPT);
        fflush(stdout);

        if (read_command_line(line) == -1) {
            printf("\nexit\n");
            break;
        }

        preprocess_line(line, processed_line);

        int num_cmds = parse_command_line(processed_line, cmds);

        if (num_cmds > 0) {
            execute_pipeline(cmds, num_cmds);
        }
    }

    return 0;
}
