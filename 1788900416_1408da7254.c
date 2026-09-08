#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Logger {
    static Logger* instance;
    void log(const char* message) {
        printf("LOG: %s\n", message);
    }
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger() {}
};
Logger* Logger::instance = nullptr;

Logger* get_logger() {
    if (!Logger::instance) {
        Logger::instance = new Logger();
    }
    return Logger::instance;
}

// Strategy Design Pattern
typedef void (*LogStrategy)(const char*);

struct LoggerStrategy {
    LogStrategy strategy;
    LoggerStrategy(LogStrategy s) : strategy(s) {}
};

void log_to_file(const char* message) {
    printf("FILE: %s\n", message);
}

void log_to_console(const char* message) {
    printf("CONSOLE: %s\n", message);
}

// Context
struct LoggerContext {
    LoggerStrategy* strategy;
    LoggerContext(LoggerStrategy* s) : strategy(s) {}
    void log(const char* message) {
        strategy->strategy(message);
    }
};

int main() {
    srand(time(0));
    LogStrategy strategies[] = {log_to_file, log_to_console};
    int strategy_index = rand() % 2;
    LoggerStrategy logger_strategy(strategies[strategy_index]);
    LoggerContext logger_context(&logger_strategy);

    logger_context.log("This is a test message");

    return 0;
}