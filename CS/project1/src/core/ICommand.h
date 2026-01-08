//
// Created by l-1124 on 2026/1/1.
//

#ifndef CS_ICOMMAND_H
#define CS_ICOMMAND_H

#include <string>
#include <vector>
#include <memory>
#include <algorithm>

struct OptionMeta {
    std::string shortOpt;
    std::string longOpt;
    std::string description;
};

struct ArgumentMeta {
    std::string name;
    std::string description;
    bool required = true;
};

struct CommandMetadata {
    std::string description;
    std::string usage;
    std::vector<ArgumentMeta> args;
    std::vector<OptionMeta> options;
};

class CommandOptions {
public:
    std::vector<std::string> shortOptions;
    std::vector<std::string> longOptions;

    /**
     * @brief 检查是否存在指定选项(同时检查短选项和长选项)
     * @param shortOpt 短选项名(单字符，不包含-)
     * @param longOpt 长选项名(不包含--)
     * @return 如果短选项或长选项存在则返回true
     */
    [[nodiscard]] bool hasOption(const std::string &shortOpt, const std::string &longOpt = "") const {
        if (!shortOpt.empty()) {
            if (std::find(shortOptions.begin(), shortOptions.end(), shortOpt) != shortOptions.end()) {
                return true;
            }
        }

        if (!longOpt.empty()) {
            if (std::find(longOptions.begin(), longOptions.end(), longOpt) != longOptions.end()) {
                return true;
            }
        }

        return false;
    }

    [[nodiscard]] bool empty() const {
        return shortOptions.empty() && longOptions.empty();
    }
};

struct CommandContext {
    std::string &currentPath;

    explicit CommandContext(std::string &path) : currentPath(path) {
    }
};


class ICommand {
public:
    virtual ~ICommand() = default;

    /**
     * @brief 执行命令
     * @param args 普通参数列表(非选项)
     * @param options 命令选项(包含短选项和长选项)
     * @param context 命令执行上下文(包含当前路径等)
     */
    virtual void execute(
        const std::vector<std::string> &args,
        const CommandOptions &options,
        CommandContext &context
    ) = 0;

    [[nodiscard]] virtual CommandMetadata getMetadata() const = 0;

    [[nodiscard]] virtual std::unique_ptr<ICommand> clone() const = 0;
};

#endif //CS_ICOMMAND_H
