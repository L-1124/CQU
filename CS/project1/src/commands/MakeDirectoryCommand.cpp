//
// Created by l-1124 on 2026/1/5.
//
#include <filesystem>
#include <iostream>
namespace fs = std::filesystem;

#include "core/ICommand.h"
#include "utils/Console.h"
#include "core/CommandRegistry.h"


class MakeDirectoryCommand final : public ICommand {
public:
    void execute(const std::vector<std::string> &args,
                 const CommandOptions &options,
                 CommandContext &context) override {
        if (args.empty()) {
            Console::printError("缺少目录名称");
            std::cout << "用法: md <目录1> [目录2] [...]" << std::endl;
            Console::printHint("使用 'help md' 查看详细帮助");
            return;
        }

        for (const auto &dirName: args) {
            try {
                fs::path dirPath(dirName);
                if (fs::exists(dirPath)) {
                    if (fs::is_directory(dirPath)) {
                        Console::printHint("目录已存在: " + dirName);
                    } else {
                        Console::printError("路径已存在但不是目录: " + dirName);
                    }
                    continue;
                }
                fs::create_directories(dirPath);
                Console::printSuccess("已创建目录: " + dirName);
            } catch (const fs::filesystem_error &e) {
                Console::printError("创建目录失败 '" + dirName + "': " + e.what());
            } catch (const std::exception &e) {
                Console::printError("未知错误 '" + dirName + "': " + e.what());
            }
        }
    }

    [[nodiscard]] CommandMetadata getMetadata() const override {
        return {
            "创建一个或多个目录",
            "md <目录1> [目录2] [...]",
            {{"目录", "要创建的目录路径(可指定多个)", true}},
            {}
        };
    }

    [[nodiscard]] std::unique_ptr<ICommand> clone() const override {
        return std::make_unique<MakeDirectoryCommand>(*this);
    }
};

static CommandRegistrationHelper<MakeDirectoryCommand> register_md("md", "mkdir");;
