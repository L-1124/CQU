//
// Created by l-1124 on 2026/1/1.
//

#ifndef CS_PARSER_H
#define CS_PARSER_H

#include <string>
#include <vector>

/**
 * @brief 命令行解析
 */
class Parser {
public:
    std::vector<std::string> arguments;
    std::vector<std::string> shortOptions;
    std::vector<std::string> longOptions;

    /**
     * @brief 解析命令行输入
     * 将输入的整行字符串分割为参数和选项，支持处理引号和转义字符
     * @param cmdLine 用户输入的完整命令行字符串
     */
    void parse(const std::string &cmdLine);

    /**
     * @brief 清空所有解析结果
     */
    void clear() {
        arguments.clear();
        shortOptions.clear();
        longOptions.clear();
    }
};

#endif //CS_PARSER_H
