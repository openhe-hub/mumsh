// parser.c
#include "mumsh.h"

int read_command_line(char *line) {
    // fgets的逻辑...
    // 如果是EOF (Ctrl+D)，返回-1
    return 0;
}

int parse_command_line(char *line, command_t *cmd) {
    // 这里是解析的核心逻辑
    // 1. 初始化 cmd 结构体
    // 2. 使用 strtok 分割字符串
    // 3. 循环检查每个 token 是 '<', '>', '>>' 还是普通参数
    // 4. 填充 cmd->argv, cmd->input_file, cmd->output_file 等
    // 5. 确保 cmd->argv 最后是 NULL
    // TODO: 未来扩展此函数以支持管道'|'，可以将其分割成多个 command_t
    return 1; // 目前只处理一个简单命令
}