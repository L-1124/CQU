//
// Created by l-1124 on 2026/1/6.
//

#ifndef FILEMANAGER_CONSOLE_H
#define FILEMANAGER_CONSOLE_H
#include <string>


class Console {
public:
    static void printRow(const std::string &visibleText, const std::string &printedText,
                         const std::string &description);

    static void printTitle(const std::string &title);

    static void printSection(const std::string &header);

    static void printError(const std::string &msg);

    static void printSuccess(const std::string &msg);

    static void printHint(const std::string &msg);
};


#endif //FILEMANAGER_CONSOLE_H
