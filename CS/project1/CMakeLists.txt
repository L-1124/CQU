cmake_minimum_required(VERSION 3.10)
project(FileManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 解决编码问题
if (MSVC)
    add_compile_options(/utf-8)
else ()
    add_compile_options("-finput-charset=UTF-8" "-fexec-charset=UTF-8")
endif ()

set(SOURCE_FILES
        src/main.cpp
        src/utils/Parser.cpp
        src/commands/MakeDirectoryCommand.cpp
        src/commands/CopyCommand.cpp
        src/commands/ListCommand.cpp
        src/core/CommandRegistry.cpp
        src/commands/RemoveCommand.cpp
        src/commands/RemoveCommand.cpp
        src/commands/ChangeDirectoryCommand.cpp
        src/commands/HelpCommand.cpp
        src/commands/ClearCommand.cpp
        src/commands/ExitCommand.cpp
        src/App.cpp
        src/App.h
        src/utils/Color.h
        src/utils/Console.h
        src/utils/Console.cpp
)

add_executable(FileManager ${SOURCE_FILES})

target_include_directories(FileManager PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# 解决 MinGW 动态链接
if (MINGW)
    set(CMAKE_EXE_LINKER_FLAGS "-static -static-libgcc -static-libstdc++")
endif ()

# 解决跨平台 std::filesystem 链接处理
if (NOT MSVC)
    target_link_libraries(FileManager stdc++fs)
endif ()