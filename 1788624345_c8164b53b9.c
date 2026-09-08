#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Singleton Design Pattern
static FILE* logFile = NULL;

FILE* getLogFile() {
    if (logFile == NULL) {
        logFile = fopen("app.log", "a");
    }
    return logFile;
}

void logMessage(const char* message) {
    FILE* file = getLogFile();
    if (file != NULL) {
        fprintf(file, "%s\n", message);
        fclose(file);
    }
}

int main() {
    char buffer[MAX_SIZE];
    printf("Enter a message to log: ");
    fgets(buffer, MAX_SIZE, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    logMessage(buffer);
    return 0;
}