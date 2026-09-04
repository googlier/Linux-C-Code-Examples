#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static FILE *logFile = NULL;

FILE* getLogFile() {
    if (logFile == NULL) {
        logFile = fopen("log.txt", "w");
        if (logFile == NULL) {
            fprintf(stderr, "Failed to create log file\n");
            exit(1);
        }
    }
    return logFile;
}

void logMessage(const char *message) {
    FILE *file = getLogFile();
    fprintf(file, "%s\n", message);
    fflush(file);
}

// Problem: Generate a random number between 1 and 100 and log it

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    logMessage("Random number generated: ");
    logMessage(itoa(randomNumber, NULL, 10));
    logMessage("Logged successfully");
    fclose(getLogFile());
    return 0;
}