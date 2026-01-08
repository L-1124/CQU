//
// Created by l-1124 on 2026/1/6.
//

#ifndef FILEMANAGER_APP_H
#define FILEMANAGER_APP_H

#include <string>
#include <vector>

class App final {
private:
    App();

    ~App() = default;

    bool m_isRunning;
    std::string m_currentPath;

    void setupTerminal();

    void printWelcome();

    void printPrompt();

    /**
     * @brief 处理用户输入的命令
     * @param input 用户输入的完整命令行
     * @return 如果命令成功处理返回true
     */
    bool processCommand(const std::string &input);

public:
    App(const App &) = delete;

    App &operator=(const App &) = delete;


    static App &getInstance();

    bool initialize();

    void run();

    void shutdown();

    void clearScreen();

    [[nodiscard]] bool isRunning() const { return m_isRunning; }
    void stop() { m_isRunning = false; }
};

#endif //FILEMANAGER_APP_H
