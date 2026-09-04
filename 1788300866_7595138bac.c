#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern to manage a single instance of a logger
typedef struct Logger {
    int logLevel;
} Logger;

Logger* loggerInstance = NULL;

Logger* getLoggerInstance(int logLevel) {
    if (loggerInstance == NULL) {
        loggerInstance = (Logger*)malloc(sizeof(Logger));
        loggerInstance->logLevel = logLevel;
    }
    return loggerInstance;
}

void logMessage(int level, char* message) {
    Logger* logger = getLoggerInstance(level);
    if (logger->logLevel <= level) {
        printf("Log Level %d: %s\n", level, message);
    }
}

int main() {
    srand(time(NULL));
    int randomLevel = rand() % 4 + 1;
    logMessage(randomLevel, "This is a log message.");
    return 0;
}