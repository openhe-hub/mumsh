// main.c
#include <stdio.h>

#include "mumsh.h"
#include "parser.h"
#include "execute.h"

int main(void) {
    char line[MAX_LINE];
    char processed_line[MAX_LINE];
    command_t cmd;

    while (1) {
        printf(PROMPT);
        fflush(stdout);

        if (read_command_line(line) == -1) {
            printf("exit\n");
            break;
        }

        preprocess_line(line, processed_line);

        int num_cmds = parse_command_line(processed_line, &cmd);

        if (num_cmds > 0) {
            execute_pipeline(&cmd, num_cmds);
        }
    }

    return 0;
}
