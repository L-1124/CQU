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

class RemoveCommand final : public ICommand {
public:
    void execute(const std::vector<std::string> &args,
                 const CommandOptions &options,
                 CommandContext &context) override {
        // 检查参数
        if (args.empty()) {
            Console::printError("缺少文件或目录名称");
            std::cout << "用法: rm [-r|--recursive] <文件/目录1> [文件/目录2] [...]" << std::endl;
            Console::printHint("使用 'help rm' 查看详细帮助");
            return;
        }

        // 检查是否有递归选项
        bool recursive = options.hasOption("r", "recursive") ||
                         options.hasOption("R", "recursive");

        // 遍历所有要删除的路径
        for (const auto &pathStr: args) {
            try {
                fs::path path(pathStr);

                // 检查路径是否存在
                if (!fs::exists(path)) {
                    Console::printError("路径不存在: " + pathStr);
                    continue;
                }

                if (fs::is_directory(path)) {
                    if (!recursive) {
                        Console::printError("'" + pathStr + "' 是一个目录,需要使用 -r 或 --recursive 选项");
                        continue;
                    }

                    uintmax_t removedCount = fs::remove_all(path);
                    Console::printSuccess("已删除目录: " + pathStr + " (删除了 " + std::to_string(removedCount) + " 个项目)");
                } else if (fs::is_regular_file(path)) {
                    fs::remove(path);
                    Console::printSuccess("已删除文件: " + pathStr);
                } else {
                    Console::printHint("'" + pathStr + "' 不是常规文件或目录");
                }
            } catch (const fs::filesystem_error &e) {
                Console::printError("删除失败 '" + pathStr + "': " + e.what());
            } catch (const std::exception &e) {
                Console::printError("未知错误 '" + pathStr + "': " + e.what());
            }
        }
    }

    [[nodiscard]] CommandMetadata getMetadata() const override {
        return {
            "删除文件或目录",
            "rm [-r|--recursive] <\u6587\u4ef6/\u76ee\u5f551> [\u6587\u4ef6/\u76ee\u5f552] [...]",
            {{"文件/目录", "要删除的文件或目录路径(可指定多个)", true}},
            {
                {"r", "recursive", "递归删除目录及其内容"}
            }
        };
    }

    [[nodiscard]] std::unique_ptr<ICommand> clone() const override {
        return std::make_unique<RemoveCommand>(*this);
    }
};

static CommandRegistrationHelper<RemoveCommand> register_rm("rm", "del");
