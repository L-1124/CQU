//
// Created by l-1124 on 2026/1/1.
//

#include "CommandRegistry.h"
#include <iostream>

CommandRegistry& CommandRegistry::instance() {
    static CommandRegistry instance;
    return instance;
}

void CommandRegistry::registerCommand(const std::string& name, CreatorFunc creator) {
    registerCommand(name, "", std::move(creator));
}

void CommandRegistry::registerCommand(const std::string& name, const std::string& alias, CreatorFunc creator) {
    if (name.empty()) {
        std::cerr << "[Error] 无法注册命令:命令名称不能为空" << std::endl;
        return;
    }
    if (!creator) {
        std::cerr << "[Error] 无法注册命令 '" << name << "':创建函数无效" << std::endl;
        return;
    }
    if (commandMap_.find(name) != commandMap_.end()) {
        std::cerr << "[Warning] 命令 '" << name << "' 已注册,将被覆盖" << std::endl;
    }
    commandMap_[name] = std::move(creator);
    if (!alias.empty()) {
        if (hasCommand(alias)) {
            std::cerr<< "[Warning] 已存在与别名 '" << alias <<"' 相同的命令，将不会添加别名"<<std::endl;
            return;
        }
        if (commandAlias_.find(alias) != commandAlias_.end()) {
            std::cerr << "[Warning] 别名 '" << alias << "' 已存在,将被覆盖为指向 '" << name << "'" << std::endl;
        }
        commandAlias_[alias] = name;
    }
}

std::string CommandRegistry::getOriginalCommand(const std::string& name) const {
    auto it = commandAlias_.find(name);
    if (it != commandAlias_.end()) {
        return it->second;
    }
    return "";
}

std::unique_ptr<ICommand> CommandRegistry::create(const std::string& name) const {
    if (name.empty()) {
        return nullptr;
    }
    std::string actualName = name;
    auto aliasIt = commandAlias_.find(name);
    if (aliasIt != commandAlias_.end()) {
        actualName = aliasIt->second;
    }

    auto it = commandMap_.find(actualName);
    if (it != commandMap_.end()) {
        try {
            if (it->second) {
                return it->second();
            }
        } catch (const std::exception& e) {
            std::cerr << "[Error] 创建命令 '" << actualName << "' 时发生异常: " << e.what() << std::endl;
        } catch (...) {
            std::cerr << "[Error] 创建命令 '" << actualName << "' 时发生未知异常" << std::endl;
        }
    }
    
    return nullptr;
}

std::vector<std::string> CommandRegistry::getCommandNames() const {
    std::vector<std::string> names;
    names.reserve(commandMap_.size());
    for (const auto& pair : commandMap_) {
        names.push_back(pair.first);
    }
    return names;
}

bool CommandRegistry::hasCommand(const std::string& name) const {
    if (name.empty()) {
        return false;
    }
    if (commandMap_.find(name) != commandMap_.end()) {
        return true;
    }
    if (commandAlias_.find(name) != commandAlias_.end()) {
        return true;
    }
    return false;
}

std::vector<std::string> CommandRegistry::getAliases(const std::string &commandName) const {
    std::vector<std::string> aliases;
    for (const auto &pair : commandAlias_) {
        if (pair.second == commandName) {
            aliases.push_back(pair.first);
        }
    }
    return aliases;
}
