#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE *logFile = NULL;

FILE* getLogFile() {
    if (logFile == NULL) {
        logFile = fopen("app.log", "w");
        if (logFile == NULL) {
            perror("Failed to open log file");
            exit(EXIT_FAILURE);
        }
    }
    return logFile;
}

void logMessage(const char *message) {
    FILE *file = getLogFile();
    fprintf(file, "%s\n", message);
    fflush(file);
}

// Factory Design Pattern
typedef void (*Command)();
void command1() {
    logMessage("Command 1 executed");
}

void command2() {
    logMessage("Command 2 executed");
}

Command getCommand(int type) {
    switch (type) {
        case 1:
            return command1;
        case 2:
            return command2;
        default:
            logMessage("Invalid command type");
            return NULL;
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1; // Randomly choose between 1 and 2
    Command cmd = getCommand(type);
    if (cmd != NULL) {
        cmd();
    }
    if (logFile != NULL) {
        fclose(logFile);
    }
    return 0;
}