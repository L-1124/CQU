//
// Created by l-1124 on 2026/1/1.
//

#include "Parser.h"

// TODO: 使用 `std::optional` 优化引号处理
void Parser::parse(const std::string &cmdLine) {
    // 清空之前的解析结果
    clear();
    std::string currentToken;
    bool inQuotes = false;
    bool isOption = false;
    bool isLongOption = false;
    int quoteChar = 0;

    for (size_t i = 0; i < cmdLine.length(); ++i) {
        const char currentChar = cmdLine[i];

        if (!inQuotes && !isOption && currentChar == '-') {
            if (i + 1 < cmdLine.length() && cmdLine[i + 1] == '-') {
                isLongOption = true;
                ++i;
            } else {
                isLongOption = false;
            }
            isOption = true;
            continue;
        }

        // 处理引号
        if ((currentChar == '"' || currentChar == '\'') &&
            (quoteChar == 0 || quoteChar == currentChar)) {
            inQuotes = !inQuotes;
            quoteChar = inQuotes ? currentChar : 0;
            continue;
        }

        // 处理空白字符(非引号内)
        if (!inQuotes && std::isspace(static_cast<unsigned char>(currentChar))) {
            if (!currentToken.empty()) {
                if (isOption) {
                    if (isLongOption) {
                        longOptions.push_back(currentToken);
                    } else {
                        shortOptions.push_back(currentToken);
                    }
                } else {
                    arguments.push_back(currentToken);
                }
                currentToken.clear();
                isOption = false;
            }
        } else {
            currentToken += currentChar;
        }
    }

    if (!currentToken.empty()) {
        if (isOption) {
            if (isLongOption) {
                longOptions.push_back(currentToken);
            } else {
                shortOptions.push_back(currentToken);
            }
        } else {
            arguments.push_back(currentToken);
        }
    }
}
