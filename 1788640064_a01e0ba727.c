#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Logger {
    static Logger* instance;
    FILE* file;
    Logger() {
        file = fopen("log.txt", "w");
    }
    ~Logger() {
        fclose(file);
    }
    static Logger* getInstance() {
        if (instance == NULL) {
            instance = new Logger();
        }
        return instance;
    }
    void log(const char* message) {
        fprintf(file, "%s\n", message);
    }
};
Logger* Logger::instance = NULL;

// Strategy Pattern
typedef void (*LogStrategy)(const char*);

void fileLog(const char* message) {
    Logger* logger = Logger::getInstance();
    logger->log(message);
}

void consoleLog(const char* message) {
    printf("%s\n", message);
}

// Context
void logMessage(const char* message, LogStrategy strategy) {
    strategy(message);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        logMessage("Logging to file", fileLog);
    } else {
        logMessage("Logging to console", consoleLog);
    }

    return 0;
}