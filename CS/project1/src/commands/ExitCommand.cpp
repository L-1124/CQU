//
// Created by l-1124 on 2026/1/6.
//

#include "core/ICommand.h"
#include "core/CommandRegistry.h"
#include "App.h"

class ExitCommand final : public ICommand {
public:
    void execute(const std::vector<std::string> &args,
                 const CommandOptions &options,
                 CommandContext &context) override {
        App::getInstance().stop();
    }

    [[nodiscard]] CommandMetadata getMetadata() const override {
        return {
            "退出程序",
            "exit",
            {},
            {}
        };
    }

    [[nodiscard]] std::unique_ptr<ICommand> clone() const override {
        return std::make_unique<ExitCommand>(*this);
    }
};

static CommandRegistrationHelper<ExitCommand> register_exit("exit");
