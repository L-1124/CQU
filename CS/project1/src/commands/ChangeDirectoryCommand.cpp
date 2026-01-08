//
// Created by l-1124 on 2026/1/6.
//

#include <filesystem>
#include <iostream>
#include <string>
#include <vector>
namespace fs = std::filesystem;

#include "core/ICommand.h"
#include "core/CommandRegistry.h"
#include "utils/Console.h"

class ChangeDirectoryCommand final : public ICommand {
public:
    void execute(const std::vector<std::string> &args,
                 const CommandOptions &options,
                 CommandContext &context) override {
        if (args.empty()) {
            std::cout << context.currentPath << std::endl;
            return;
        }

        try {
            fs::path newPath(args[0]);
            if (newPath.is_relative()) {
                newPath = fs::path(context.currentPath) / newPath;
            }
            newPath = fs::weakly_canonical(newPath);
            if (!fs::exists(newPath)) {
                Console::printError("路径不存在: " + args[0]);
                return;
            }

            if (!fs::is_directory(newPath)) {
                Console::printError("不是目录: " + args[0]);
                return;
            }

            context.currentPath = newPath.string();
            fs::current_path(newPath);
        } catch (const fs::filesystem_error &e) {
            Console::printError("切换目录失败: " + std::string(e.what()));
        } catch (const std::exception &e) {
            Console::printError("未知错误: " + std::string(e.what()));
        }
    }

    [[nodiscard]] CommandMetadata getMetadata() const override {
        return {
            "切换当前工作目录",
            "cd [\u76ee\u5f55]",
            {{"目录", "要切换到的目录路径", false}},
            {}
        };
    }

    [[nodiscard]] std::unique_ptr<ICommand> clone() const override {
        return std::make_unique<ChangeDirectoryCommand>(*this);
    }
};

static CommandRegistrationHelper<ChangeDirectoryCommand> register_cd("cd");
