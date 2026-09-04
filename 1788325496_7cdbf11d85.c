#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON_INSTANCE(type, ...) \
    ({ \
        static type* instance = NULL; \
        if (instance == NULL) { \
            instance = (type*)malloc(sizeof(type)); \
            if (instance == NULL) { \
                fprintf(stderr, "Memory allocation failed\n"); \
                exit(EXIT_FAILURE); \
            } \
            new (instance) type(__VA_ARGS__); \
        } \
        instance; \
    })

// Singleton Class
class Logger {
public:
    static Logger* getInstance() {
        return GET_SINGLETON_INSTANCE(Logger);
    }

    void log(const char* message) {
        printf("[%s] %s\n", getCurrentTime(), message);
    }

private:
    Logger() {}

    static char* getCurrentTime() {
        time_t now = time(NULL);
        struct tm* timeinfo = localtime(&now);
        static char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
        return buffer;
    }
};

int main() {
    Logger::getInstance()->log("Program started");
    Logger::getInstance()->log("Generating random number");
    int random_number = rand() % 100;
    printf("Random number: %d\n", random_number);
    Logger::getInstance()->log("Program ended");
    return 0;
}