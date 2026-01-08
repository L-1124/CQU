//
// Created by l-1124 on 2026/1/6.
//

#include <iostream>
#include <algorithm>
#include <iomanip>

#include "core/ICommand.h"
#include "core/CommandRegistry.h"
#include "utils/Color.h"
#include "utils/Console.h"

class HelpCommand final : public ICommand {
public:
    void execute(const std::vector<std::string> &args,
                 const CommandOptions &options,
                 CommandContext &context) override {
        std::string commandName;
        if (!args.empty()) {
            commandName = args[0];
        }

        if (commandName.empty()) {
            displayAllCommands();
        } else {
            displayCommandHelp(commandName);
        }
    }

private:
    void displayAllCommands() const {
        auto &registry = CommandRegistry::instance();
        Console::printSection("可用命令");

        auto commands = registry.getCommandNames();
        std::sort(commands.begin(), commands.end());

        for (const auto &cmd: commands) {
            auto command = registry.create(cmd);
            if (!command) continue;

            auto meta = command->getMetadata();
            auto aliases = registry.getAliases(cmd);

            std::string visible = cmd;
            std::string printed = std::string(Color::BOLD_GREEN) + cmd + Color::RESET;

            if (!aliases.empty()) {
                std::string suffix = ", " + aliases[0];
                visible += suffix;
                printed += std::string(Color::DIM) + suffix + Color::RESET;
            }

            Console::printRow(visible, printed, meta.description);
        }

        std::cout << std::endl;
        Console::printHint("使用 'help <命令>' 查看详细用法");
    }

    void displayCommandHelp(const std::string &commandName) const {
        auto &registry = CommandRegistry::instance();
        auto command = registry.create(commandName);

        if (command) {
            auto meta = command->getMetadata();
            Console::printTitle("命令: " + commandName);
            std::cout << "  " << meta.description << "\n\n";
            Console::printSection("用法:");
            std::cout << "  " << commandName << " " << meta.usage << "\n\n";

            displayCommandArgs(meta.args);
            displayCommandOptions(meta.options);
        } else {
            Console::printError("未知命令 '" + commandName + "'");
        }
    }

    void displayCommandArgs(const std::vector<ArgumentMeta> &args) const {
        if (args.empty()) return;

        Console::printSection("参数:");
        for (const auto &arg: args) {
            std::string name = arg.name;
            std::string printedName = std::string(Color::BOLD_CYAN) + arg.name + Color::RESET;
            if (!arg.required) {
                name += " (opt)";
                printedName += std::string(Color::YELLOW) + " (opt)" + Color::RESET;
            }

            Console::printRow(name, printedName, arg.description);
        }
        std::cout << std::endl;
    }

    void displayCommandOptions(const std::vector<OptionMeta> &options) const {
        if (options.empty()) return;

        Console::printSection("选项:");
        for (const auto &opt: options) {
            std::string visible = "";
            std::string printed = "";

            bool hasShort = !opt.shortOpt.empty();
            bool hasLong = !opt.longOpt.empty();

            if (hasShort) {
                visible += "-" + opt.shortOpt;
                printed += std::string(Color::BOLD_GREEN) + "-" + opt.shortOpt + Color::RESET;
            }

            if (hasShort && hasLong) {
                visible += ", ";
                printed += ", ";
            }

            if (hasLong) {
                visible += "--" + opt.longOpt;
                printed += std::string(Color::BOLD_GREEN) + "--" + opt.longOpt + Color::RESET;
            }

            Console::printRow(visible, printed, opt.description);
        }
        std::cout << std::endl;
    }

    [[nodiscard]] CommandMetadata getMetadata() const override {
        return {
            "显示帮助信息",
            "help [命令]",
            {{"命令", "要查看帮助的命令名称", false}},
            {}
        };
    }

    [[nodiscard]] std::unique_ptr<ICommand> clone() const override {
        return std::make_unique<HelpCommand>(*this);
    }
};

static CommandRegistrationHelper<HelpCommand> register_help("help");
