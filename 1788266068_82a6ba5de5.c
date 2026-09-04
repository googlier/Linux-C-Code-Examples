#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* logFile = NULL;

FILE* getLogFile() {
    if (logFile == NULL) {
        logFile = fopen("app.log", "a");
        if (logFile == NULL) {
            printf("Failed to open log file\n");
            exit(EXIT_FAILURE);
        }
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
    srand(time(NULL));

    int randomValue = rand() % 100;

    if (randomValue < 50) {
        logMessage("Random value is less than 50");
    } else {
        logMessage("Random value is 50 or greater");
    }

    return 0;
}