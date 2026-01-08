//
// Created by l-1124 on 2026/1/6.
//

#include <iostream>


#include "Console.h"
#include "Color.h"

void Console::printRow(const std::string &visibleText, const std::string &printedText, const std::string &description) {
    const int COLUMN_WIDTH = 28;
    std::cout << "  " << printedText;
    int padding = COLUMN_WIDTH - static_cast<int>(visibleText.length());
    if (padding < 2) {
        std::cout << "\n" << std::string(COLUMN_WIDTH + 2, ' ');
    } else {
        std::cout << std::string(padding, ' ');
    }
    std::cout << Color::GRAY << description << Color::RESET << std::endl;
}

void Console::printTitle(const std::string &title) {
    std::cout << "\n" << Color::BOLD_CYAN << title << Color::RESET << "\n" << std::endl;
}

void Console::printSection(const std::string &header) {
    std::cout << Color::BOLD_WHITE << header << Color::RESET << std::endl;
}

void Console::printError(const std::string &msg) {
    std::cerr << Color::RED << "错误: " << Color::RESET << msg << std::endl;
}

void Console::printHint(const std::string &msg) {
    std::cout << Color::YELLOW << "提示: " << Color::RESET << msg << std::endl;
}

void Console::printSuccess(const std::string &msg) {
    std::cout << Color::GREEN << "成功: " << Color::RESET << msg << std::endl;
}
