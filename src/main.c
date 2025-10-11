#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <signal.h>
#include <string.h>

#ifndef __CPPCHECK__ 
#include "mumsh.h"    // cppcheck-suppress missingInclude NOLINT
#include "parser.h"   // cppcheck-suppress missingInclude NOLINT
#include "execute.h"  // cppcheck-suppress missingInclude NOLINT
#endif

static volatile sig_atomic_t g_sigint_received = 0; // NOLINT

void handle_sigint(int sig) {
    (void)sig;
    g_sigint_received = 1;
}

#define READ_INTERRUPTED 2 

int interruptible_read_command_line(char *line) {
    if (fgets(line, MAX_LINE, stdin) == NULL) {
        if (g_sigint_received) {
            return READ_INTERRUPTED;
        }
        if (feof(stdin)) {
            return -1; // EOF
        }
        return -1; // Error
    }
    line[strcspn(line, "\n")] = '\0';
    return 0;
}


int main(void) {
    char line[MAX_LINE];
    char processed_line[MAX_LINE];
    command_t cmds[MAX_CMDS];

    struct sigaction sa;
    sa.sa_handler = handle_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0; 
    sigaction(SIGINT, &sa, NULL);

    while (1) {
        g_sigint_received = 0; 
        
        printf("%s", PROMPT);
        fflush(stdout);

        int read_status = interruptible_read_command_line(line);

        if (g_sigint_received) {
            printf("\n");
            continue;
        }
        
        if (read_status == -1) { // EOF
            printf("\nexit\n");
            break;
        }
        
        if (read_status == READ_INTERRUPTED || line[0] == '\0') {
            continue;
        }

        preprocess_line(line, processed_line);
        int num_cmds = parse_command_line(processed_line, cmds);

        if (num_cmds > 0) {
            execute_pipeline(cmds, num_cmds);
        }
    }

    return 0;
}
