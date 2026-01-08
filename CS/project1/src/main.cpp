//
// Created by l-1124 on 2026/1/5.
//

#include "App.h"

/**
 * @brief 主程序入口
 */

int main() {
    auto& app = App::getInstance();
    
    if (!app.initialize()) {
        return 1;
    }
    
    app.run();
    app.shutdown();
    
    return 0;
}
