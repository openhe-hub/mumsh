#include <stdio.h>
#include <signal.h>
#include <errno.h>
#include <string.h>

#include "mumsh.h"
#include "parser.h"
#include "execute.h"

// 1. 全局标志位
volatile sig_atomic_t g_sigint_received = 0;

// 2. 信号处理器只设置标志
void handle_sigint(int sig) {
    (void)sig;
    g_sigint_received = 1;
}

// 我们需要一个能被信号中断的读取函数
// 它在被中断时返回一个特殊值
#define READ_INTERRUPTED 2 

int interruptible_read_command_line(char *line) {
    if (fgets(line, MAX_LINE, stdin) == NULL) {
        // 检查是否是被我们的信号处理器中断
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

    // 使用 sigaction 更健壮
    struct sigaction sa;
    sa.sa_handler = handle_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0; // 不要设置 SA_RESTART，我们想让 fgets 被中断
    sigaction(SIGINT, &sa, NULL);

    while (1) {
        // 3. 在循环开始时重置标志
        g_sigint_received = 0; 
        
        printf(PROMPT);
        fflush(stdout);

        int read_status = interruptible_read_command_line(line);

        // 4. 在读取后检查标志
        if (g_sigint_received) {
            // 如果标志被设置了 (无论是空闲时还是sleep时按Ctrl+C)，
            // 打印一个换行，然后 continue 到下一次循环，
            // 这样就会自然地打印出唯一的、正确的提示符。
            printf("\n");
            continue;
        }
        
        if (read_status == -1) { // EOF
            printf("\nexit\n");
            break;
        }
        
        // 如果读取被中断了，但标志没被设置（不太可能，但作为保险）
        // 或者读到了空行，我们直接开始下一次循环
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
