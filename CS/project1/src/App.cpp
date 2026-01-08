//
// Created by l-1124 on 2026/1/6.
//

#ifdef _WIN32
#include <windows.h>
#endif

#include "App.h"
#include "core/CommandRegistry.h"
#include "utils/Parser.h"
#include "utils/Color.h"

#include <iostream>
#include <filesystem>
#include <iomanip>
#include <algorithm>

#include "utils/Console.h"

namespace fs = std::filesystem;

App::App() : m_isRunning(false) {
    m_currentPath = fs::current_path().string();
}

App &App::getInstance() {
    static App app;
    return app;
}

bool App::initialize() {
    try {
        setupTerminal();
        printWelcome();
        m_isRunning = true;
        return true;
    } catch (const std::exception &e) {
        std::cerr << "初始化失败: " << e.what() << std::endl;
        return false;
    }
}

void App::setupTerminal() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

void App::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    printWelcome();
}

void App::printWelcome() {
    std::cout << Color::BOLD_CYAN << R"(
    ________  ___
   / ____/  |/  /
  / /_  / /|_/ / 
 / __/ / /  / /  
/_/   /_/  /_/   
                               
)" << Color::RESET;
    std::cout << Color::GRAY << "输入 " << Color::BOLD_WHITE << "help" << Color::GRAY << " 查看可用命令列表" << Color::RESET << "\n" << std::endl;
}

void App::printPrompt() {
    std::cout << Color::BOLD_BLUE << m_currentPath
            << Color::BOLD_GREEN << " > "
            << Color::RESET << std::flush;
}

void App::run() {
    std::string input;

    while (m_isRunning) {
        printPrompt();

        if (!std::getline(std::cin, input)) {
            break;
        }
        if (input.empty() || input.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }
        try {
            processCommand(input);
        } catch (const std::exception &e) {
            std::cerr << "错误: " << e.what() << std::endl;
        } catch (...) {
            std::cerr << "未知错误发生" << std::endl;
        }
    }
}

bool App::processCommand(const std::string &input) {
    Parser parser;
    parser.parse(input);

    if (parser.arguments.empty()) {
        return false;
    }

    std::string cmdName = parser.arguments[0];

    std::vector<std::string> args(parser.arguments.begin() + 1,
                                  parser.arguments.end());

    CommandOptions options;
    options.shortOptions = parser.shortOptions;
    options.longOptions = parser.longOptions;

    // 创建命令执行上下文
    CommandContext context(m_currentPath);

    auto &registry = CommandRegistry::instance();
    auto command = registry.create(cmdName);

    if (command) {
        command->execute(args, options, context);
        return true;
    } else {
        Console::printError("未知命令 '" + cmdName + "'");
        Console::printHint("输入 'help' 查看所有可用命令");
        return false;
    }
}

void App::shutdown() {
    m_isRunning = false;
}

