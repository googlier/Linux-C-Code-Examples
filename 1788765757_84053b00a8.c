#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_PATTERN

#ifdef SINGLETON_PATTERN
#define GET_SINGLETON_INSTANCE(cls, ...) ((cls*)cls::getInstance(__VA_ARGS__))
#else
#define GET_SINGLETON_INSTANCE(cls, ...)
#endif

class Logger {
private:
    static Logger* instance;
    Logger() {}
public:
#ifdef SINGLETON_PATTERN
    static Logger* getInstance() {
        if (instance == nullptr) {
            instance = new Logger();
        }
        return instance;
    }
#else
    static Logger* getInstance() {
        return new Logger();
    }
#endif
    void log(const char* message) {
        printf("Log: %s\n", message);
    }
};

Logger* Logger::instance = nullptr;

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    GET_SINGLETON_INSTANCE(Logger)->log("Random Number Generated: %d", randomNumber);
    return 0;
}