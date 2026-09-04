#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON(class_name) ((class_name *)class_name::getInstance())

class Logger {
private:
    static Logger* instance;
    Logger() {}

public:
    static Logger* getInstance() {
        if (instance == NULL) {
            instance = new Logger();
        }
        return instance;
    }

    void log(const char* message) {
        printf("%s\n", message);
    }
};

Logger* Logger::instance = NULL;

int main() {
    srand(time(0));
    int numLogs = rand() % 10 + 1;

    for (int i = 0; i < numLogs; i++) {
        Logger::getInstance()->log("Log entry number: " + std::to_string(i + 1));
    }

    return 0;
}