//
// Created by l-1124 on 2026/1/5.
//
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>
namespace fs = std::filesystem;

#include "core/ICommand.h"
#include "utils/Console.h"
#include "core/CommandRegistry.h"


class CopyCommand final : public ICommand {
private:

public:
    void execute(const std::vector<std::string> &args,
                 const CommandOptions &options,
                 CommandContext &context) override {
        // 检查参数数量
        if (args.size() < 2) {
            Console::printError("参数不足");
            std::cout << "用法: cp [-r|--recursive] <源路径> <目标路径>" << std::endl;
            Console::printHint("使用 'help cp' 查看详细帮助");
            return;
        }

        // 检查是否有递归选项(-r或--recursive)
        bool recursive = options.hasOption("r", "recursive") ||
                         options.hasOption("R", "recursive");

        fs::path source(args[0]);
        fs::path dest(args[1]);

        try {
            if (!fs::exists(source)) {
                Console::printError("源路径不存在: " + source.string());
                return;
            }
            bool sourceIsDir = fs::is_directory(source);
            if (sourceIsDir && !recursive) {
                Console::printError(source.string() + " 是一个目录,需要使用 -r 选项进行递归拷贝");
                return;
            }
            fs::path actualDest = dest;
            if (fs::exists(dest) && fs::is_directory(dest)) {
                actualDest = dest / source.filename();
            }
            auto copyOptions = fs::copy_options::none;
            if (recursive) {
                copyOptions = fs::copy_options::recursive;
            }
            copyOptions |= fs::copy_options::overwrite_existing;
            if (sourceIsDir) {
                fs::copy(source, actualDest, copyOptions);
                Console::printSuccess("已拷贝目录: " + source.string() + " -> " + actualDest.string());
            } else {
                fs::copy_file(source, actualDest, fs::copy_options::overwrite_existing);
                Console::printSuccess("已拷贝文件: " + source.string() + " -> " + actualDest.string());
            }
        } catch (const fs::filesystem_error &e) {
            Console::printError("拷贝失败: " + std::string(e.what()));
        } catch (const std::exception &e) {
            Console::printError("未知错误: " + std::string(e.what()));
        }
    }

    [[nodiscard]] CommandMetadata getMetadata() const override {
        return {
            "拷贝文件或目录",
            "cp [-r|--recursive] <源路径> <目标路径>",
            {
                {"源路径", "要拷贝的文件或目录", true},
                {"目标路径", "拷贝的目标位置", true}
            },
            {
                {"r", "recursive", "递归拷贝整个目录"}
            }
        };
    }

    [[nodiscard]] std::unique_ptr<ICommand> clone() const override {
        return std::make_unique<CopyCommand>(*this);
    }
};

static CommandRegistrationHelper<CopyCommand> register_cp("cp", "copy");
