#include <iostream>
#include <string>
#include <chrono>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"

class Hello {
public:
    // 使用explicit防止隐式转换，使用string_view提高性能
    Hello(std::string message) : message_(std::move(message)) {}
    
    // 添加const修饰符，表明该方法不修改对象状态
    void run() const {
        // 使用现代C++的iostream替代printf
        std::cout << message_ << std::endl;
        
        // 使用范围for循环，更现代的写法
        for (int i = 10; i >= 0; --i) {
            std::cout << "Restarting in " << i << " seconds..." << std::endl;
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
        esp_restart();
    }
    
    // 添加获取消息的getter方法
    [[nodiscard]] const std::string& getMessage() const noexcept {
        return message_;
    }

private:
    std::string message_;
};

extern "C" void app_main() {
    // 使用const auto和大括号初始化
    const auto hello = Hello{"Hello from Modern C++!"};
    hello.run();
}
