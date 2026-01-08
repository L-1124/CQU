//
// Created by l-1124 on 2026/1/6.
//

#include "core/ICommand.h"
#include "core/CommandRegistry.h"
#include "App.h"

class ClearCommand final : public ICommand {
public:
    void execute(const std::vector<std::string> &args,
                 const CommandOptions &options,
                 CommandContext &context) override {
        App::getInstance().clearScreen();
    }

    [[nodiscard]] CommandMetadata getMetadata() const override {
        return {
            "清除屏幕内容",
            "clear",
            {},
            {}
        };
    }

    [[nodiscard]] std::unique_ptr<ICommand> clone() const override {
        return std::make_unique<ClearCommand>(*this);
    }
};

static CommandRegistrationHelper<ClearCommand> register_clear("clear");
