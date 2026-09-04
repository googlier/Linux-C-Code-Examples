#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_LOG_ENTRIES 100

typedef struct {
    int size;
    char entries[MAX_LOG_ENTRIES][100];
} Logger;

Logger* loggerInstance = NULL;

Logger* Logger getInstance() {
    if (loggerInstance == NULL) {
        loggerInstance = (Logger*)malloc(sizeof(Logger));
        loggerInstance->size = 0;
    }
    return loggerInstance;
}

void Logger log(char* message) {
    Logger* logger = getInstance();
    if (logger->size < MAX_LOG_ENTRIES) {
        strcpy(logger->entries[logger->size], message);
        logger->size++;
    } else {
        printf("Logger is full!\n");
    }
}

void Logger displayLogs() {
    Logger* logger = getInstance();
    for (int i = 0; i < logger->size; i++) {
        printf("%s\n", logger->entries[i]);
    }
}

int main() {
    Logger log("Application started");
    Logger log("Processing data");
    Logger log("Data processed successfully");
    Logger log("Application ended");
    
    displayLogs();
    
    return 0;
}