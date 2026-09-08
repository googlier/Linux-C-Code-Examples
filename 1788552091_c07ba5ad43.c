#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_BUFFER_SIZE 256

typedef struct {
    char buffer[MAX_BUFFER_SIZE];
    int length;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    return &instance;
}

void writeLog(const char* message) {
    Singleton* instance = getSingleton();
    if (strlen(instance->buffer) + strlen(message) < MAX_BUFFER_SIZE - 1) {
        strcat(instance->buffer, message);
        strcat(instance->buffer, "\n");
    }
}

void printLog() {
    Singleton* instance = getSingleton();
    printf("%s", instance->buffer);
}

int main() {
    writeLog("Starting the program...");
    writeLog("Performing some operations...");
    writeLog("Program finished successfully.");
    printLog();
    return 0;
}