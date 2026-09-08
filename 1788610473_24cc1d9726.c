#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Logger {
    static Logger* instance;
    static Logger* getInstance() {
        if (instance == NULL) {
            instance = new Logger();
        }
        return instance;
    }
    void log(const char* message) {
        printf("%s\n", message);
    }
private:
    Logger() {}
    ~Logger() {}
};

Logger* Logger::instance = NULL;

void performRandomOperation() {
    int randomNumber = rand() % 100;
    if (randomNumber < 50) {
        Logger::getInstance()->log("Operation Successful");
    } else {
        Logger::getInstance()->log("Operation Failed");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        performRandomOperation();
    }
    return 0;
}