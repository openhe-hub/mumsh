// execute.c
#include "mumsh.h"

void execute_pipeline(command_t *cmds, int num_cmds) {
    // 如果没有命令，直接返回
    if (cmds[0].argv[0] == NULL) {
        return;
    }

    // --- 检查是否是单个内建命令 ---
    if (num_cmds == 1 && is_builtin_command(cmds[0].argv[0])) {
        handle_builtin_command(&cmds[0]);
        return;
    }

    // --- 执行外部命令或管道 ---
    pid_t pid = fork();
    if (pid == 0) { // 子进程
        // TODO: 处理 I/O 重定向 (open, dup2, close)
        // TODO: 为管道设置正确的 I/O

        execvp(cmds[0].argv[0], cmds[0].argv);
        perror(cmds[0].argv[0]); // 如果execvp执行到这里，说明出错了
        exit(1);
    } else if (pid > 0) { // 父进程
        // TODO: 如果不是后台任务，就等待
        wait(NULL);
    } else {
        perror("fork");
    }
}