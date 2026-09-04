#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE *instance = NULL;

FILE *getInstance() {
    if (instance == NULL) {
        instance = fopen("/tmp/log.txt", "a");
        if (instance == NULL) {
            printf("Failed to create log file\n");
            exit(1);
        }
    }
    return instance;
}

void logMessage(const char *message) {
    FILE *logFile = getInstance();
    fprintf(logFile, "%s\n", message);
    fclose(logFile);
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    logMessage("Generated random number: ");
    logMessage("Exiting...");
    return 0;
}