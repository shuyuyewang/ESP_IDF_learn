#include <cstdio>
#include <string>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"

class Hello {
public:
    Hello(const std::string &msg) : message_(msg) {}
    void run() {
        printf("%s\n", message_.c_str());
        for (int i = 10; i >= 0; --i) {
            printf("Restarting in %d seconds...\n", i);
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
        esp_restart();
    }
private:
    std::string message_;
};

extern "C" void app_main() {
    Hello hello("Hello from C++!");
    hello.run();
}
