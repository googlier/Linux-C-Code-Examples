#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    char* message;
} Logger;

Logger* getLogger() {
    static Logger instance;
    if (instance.message == NULL) {
        instance.message = (char*)malloc(100 * sizeof(char));
        strcpy(instance.message, "Log initialized\n");
    }
    return &instance;
}

void logMessage(const char* msg) {
    Logger* logger = getLogger();
    printf("%s%s", logger->message, msg);
}

int main() {
    logMessage("Application started\n");
    logMessage("Processing data...\n");
    logMessage("Data processed\n");
    logMessage("Application ended\n");
    return 0;
}