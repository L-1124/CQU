//
// Created by l-1124 on 2026/1/5.
//
#include <filesystem>
#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>

#include "utils/Color.h"
#include "utils/Console.h"
#ifdef _WIN32
#include <windows.h>
#endif
namespace fs = std::filesystem;

#include "core/ICommand.h"
#include "core/CommandRegistry.h"

// TODO: 实现自定义排序规则
class ListCommand final : public ICommand {
private:
    /**
     * @brief 判断是否是因此文件
     * Windows 下隐藏文件 OR 系统文件，都视为隐藏
     * Linux 下'.'文件视为隐藏文件
     * @param path 文件路径
     * @return 判断结果
     */
    inline static bool isHidden(fs::path path) {
#ifdef _WIN32
        DWORD attrs = GetFileAttributesW(path.c_str());
        if (attrs != INVALID_FILE_ATTRIBUTES) {
            return (attrs & FILE_ATTRIBUTE_HIDDEN) || (attrs & FILE_ATTRIBUTE_SYSTEM);
        }
        return false;
#else
        return path.filename().string()[0] == '.';
#endif
    }

    /**
     * @brief 格式化文件大小为人类可读格式
     * @param bytes 字节数
     * @return 格式化后的字符串(如 "1.5 KB")
     */
    static std::string formatSize(unsigned long long bytes) {
        const char *units[] = {"B", "KB", "MB", "GB", "TB"};
        int unitIndex = 0;
        auto size = static_cast<double>(bytes);

        while (size >= 1024.0 && unitIndex < 4) {
            size /= 1024.0;
            unitIndex++;
        }

        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << size << " " << units[unitIndex];
        return oss.str();
    }

    /**
     * @brief 显示指定目录的内容
     * @param path 目录路径
     * @param showAll 是否全部显示
     */
    static void displayDirectory(const std::string &path, const bool showAll = false) {
        fs::path dirPath(path);

        if (!fs::exists(dirPath)) {
            Console::printError("路径不存在: " + path);
            return;
        }

        if (!fs::is_directory(dirPath)) {
            Console::printError("不是目录: " + path);
            return;
        }

        try {
            std::vector<fs::directory_entry> entries;
            // 预先分配内存
            entries.reserve(32);
            for (const auto &entry: fs::directory_iterator(dirPath)) {
                entries.push_back(entry);
            }
            auto toLower = [](std::string s) {
                std::transform(s.begin(), s.end(), s.begin(),
                               [](unsigned char c) { return std::tolower(c); });
                return s;
            };

            std::sort(entries.begin(), entries.end(),
                      [toLower](const fs::directory_entry &a, const fs::directory_entry &b) {
                          const bool aIsDir = a.is_directory();
                          const bool bIsDir = b.is_directory();
                          if (aIsDir != bIsDir) {
                              return aIsDir > bIsDir;
                          }
                          return toLower(a.path().filename().string()) < toLower(b.path().filename().string());
                      });
            for (const auto &entry: entries) {
                if (!showAll && isHidden(entry.path())) continue;
                bool isDir = entry.is_directory();
                std::string sizeStr = "-";
                if (entry.is_regular_file()) {
                    sizeStr = formatSize(fs::file_size(entry));
                }

                std::string prefix;
                if (isDir) {
                    prefix = std::string(Color::BOLD_BLUE) + "[DIR] " + Color::RESET;
                } else {
                    prefix = std::string(Color::BOLD_GREEN) + "[FILE]" + Color::RESET;
                }

                std::string sizeCol = std::string(Color::YELLOW) + sizeStr + Color::RESET;
                // Pad size column
                int sizePad = 12 - (int) sizeStr.length();
                if (sizePad > 0) sizeCol = std::string(sizePad, ' ') + sizeCol;

                std::cout << prefix << "  " << sizeCol << "    " << entry.path().filename().string() << std::endl;
            }
        } catch (const fs::filesystem_error &e) {
            Console::printError("访问目录失败 '" + path + "': " + e.what());
        } catch (const std::exception &e) {
            Console::printError("未知错误 '" + path + "': " + e.what());
        }
    }

public:
    void execute(const std::vector<std::string> &args,
                 const CommandOptions &options,
                 CommandContext &context) override {
        bool showAll = options.hasOption("a", "all");
        if (args.empty()) {
            displayDirectory(".", showAll);
        } else {
            std::string path;
            for (int i = 0; i < args.size(); ++i) {
                if (i > 0) {
                    path += " ";
                }
                path += args[i];
            }
            displayDirectory(path, showAll);
        }
    }

    [[nodiscard]] CommandMetadata getMetadata() const override {
        return {
            "列出目录内容",
            "ls [-a|--all] [\u76ee\u5f55]",
            {{"目录", "要列出的目录路径", false}},
            {
                {"a", "all", "显示所有文件,包括隐藏文件"}
            }
        };
    }

    [[nodiscard]] std::unique_ptr<ICommand> clone() const override {
        return std::make_unique<ListCommand>(*this);
    }
};

static CommandRegistrationHelper<ListCommand> register_ls("ls", "dir");
