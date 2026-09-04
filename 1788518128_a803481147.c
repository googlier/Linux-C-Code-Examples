#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE *logFile = NULL;

FILE *getLogFile() {
    if (logFile == NULL) {
        logFile = fopen("app.log", "w");
        if (logFile == NULL) {
            printf("Failed to open log file\n");
            exit(1);
        }
    }
    return logFile;
}

void logMessage(const char *message) {
    FILE *file = getLogFile();
    fprintf(file, "%s\n", message);
    fclose(file);
}

// Command Design Pattern
typedef void (*Command)();

void executeCommand(Command cmd) {
    cmd();
}

void logCommand() {
    logMessage("Executing command");
}

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

    if (randomNumber < 50) {
        executeCommand(logCommand);
    } else {
        logMessage("Number is greater than or equal to 50");
    }

    return 0;
}