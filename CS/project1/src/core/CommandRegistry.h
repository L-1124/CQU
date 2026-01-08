//
// Created by l-1124 on 2026/1/1.
//


#ifndef CS_COMMANDREGISTRY_H
#define CS_COMMANDREGISTRY_H

#include <string>
#include <unordered_map>
#include <functional>
#include <memory>
#include <vector>
#include "ICommand.h"

/**
 * @brief 命令注册表 (单例)
 * 负责维护所有可用命令的映射，并提供创建命令实例的功能。
 */
class CommandRegistry {
public:
    using CreatorFunc = std::function<std::unique_ptr<ICommand>()>;

private:
    CommandRegistry() = default;

    std::unordered_map<std::string, CreatorFunc> commandMap_;
    std::unordered_map<std::string, std::string> commandAlias_;

public:
    /**
     * @brief 获取单例实例
     */
    static CommandRegistry &instance();

    /**
     * @brief 注册一个新命令
     * @param name 命令名称 (如 "md", "cp")
     * @param creator 创建该命令实例的工厂函数
     */
    void registerCommand(const std::string &name, CreatorFunc creator);

    /**
     * @brief 注册一个带命令别名的新命令
     * @param name 命令名称
     * @param alias 命令别名
     * @param creator 创建该命令实例的工厂函数
     */
    void registerCommand(const std::string &name, const std::string &alias, CreatorFunc creator);

    /**
     * @brief 根据命令别名获取命令原名
     * @param name 命令别名
     * @return 命令原名,如果别名不存在返回空字符串
     */
    std::string getOriginalCommand(const std::string &name) const;

    /**
     * @brief 根据名称创建命令实例
     * @param name 命令名称
     * @return 对应的命令对象指针，如果未找到则返回 nullptr
     */
    std::unique_ptr<ICommand> create(const std::string &name) const;

    /**
     * @brief 获取所有已注册命令的名称列表
     * @return 命令名称列表
     */
    std::vector<std::string> getCommandNames() const;

    /**
     * @brief 检查是否存在指定名称的命令
     * @param name 命令名称
     * @return 如果存在返回 true，否则 false
     */
    bool hasCommand(const std::string &name) const;

    /**
     * @brief 获取指定命令的所有别名
     * @param commandName 命令名称
     * @return 别名列表
     */
    std::vector<std::string> getAliases(const std::string &commandName) const;

    CommandRegistry(const CommandRegistry &) = delete;

    CommandRegistry &operator=(const CommandRegistry &) = delete;
};

/**
 * @brief 静态注册辅助类
 * 利用静态对象的构造函数在 main 执行前自动注册命令
 * 
 * @tparam T 具体命令类类型 (必须有默认构造函数)
 */
template<typename T>
struct CommandRegistrationHelper {
    /**
     * @brief 构造函数触发注册逻辑
     * @param name 命令名称
     * @param alias 命令别名
     */
    explicit CommandRegistrationHelper(const std::string &name, const std::string &alias = "") {
        CommandRegistry::instance().registerCommand(name, alias, [] {
            return std::make_unique<T>();
        });
    }
};

#endif
