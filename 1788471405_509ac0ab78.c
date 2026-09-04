#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instanceCount;
    void (*log)(const char*);
} Logger;

Logger* logger = NULL;

Logger* getLogger() {
    if (logger == NULL) {
        logger = (Logger*)malloc(sizeof(Logger));
        logger->instanceCount = 0;
        logger->log = printf;
    }
    logger->instanceCount++;
    return logger;
}

void logMessage(const char* message) {
    Logger* log = getLogger();
    log->log("Instance %d: %s\n", log->instanceCount, message);
}

int main() {
    logMessage("Application started");
    for (int i = 0; i < 5; i++) {
        logMessage("Processing task %d", i);
    }
    logMessage("Application ended");
    return 0;
}