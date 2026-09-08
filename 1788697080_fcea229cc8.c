#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* fileSingletonInstance = NULL;

FILE* getFileSingletonInstance() {
    if (fileSingletonInstance == NULL) {
        fileSingletonInstance = fopen("temp.log", "w");
    }
    return fileSingletonInstance;
}

void closeFileSingletonInstance() {
    if (fileSingletonInstance != NULL) {
        fclose(fileSingletonInstance);
        fileSingletonInstance = NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*log)(const char*);
} LoggerStrategy;

void consoleLog(const char* message) {
    printf("%s\n", message);
}

void fileLog(const char* message) {
    FILE* file = getFileSingletonInstance();
    if (file != NULL) {
        fprintf(file, "%s\n", message);
    }
}

void freeLog(const char* message) {
    free((void*)message);
}

LoggerStrategy consoleLogger = {consoleLog};
LoggerStrategy fileLogger = {fileLog};
LoggerStrategy freeLogger = {freeLog};

void logMessage(LoggerStrategy* strategy, const char* message) {
    strategy->log(message);
}

int main() {
    srand(time(NULL));

    LoggerStrategy* logger = NULL;
    if (rand() % 2 == 0) {
        logger = &consoleLogger;
    } else {
        logger = &fileLogger;
    }

    logMessage(logger, "This is a log message");

    if (logger == &fileLogger) {
        closeFileSingletonInstance();
    }

    return 0;
}