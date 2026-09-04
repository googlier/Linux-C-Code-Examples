#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE *logFile = NULL;

FILE *getLogFile() {
    if (logFile == NULL) {
        logFile = fopen("app.log", "a");
        if (logFile == NULL) {
            fprintf(stderr, "Failed to open log file\n");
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

// Factory Design Pattern
typedef struct {
    void (*log)(const char *);
} Logger;

Logger* createLogger(const char *type) {
    if (type == NULL) return NULL;

    if (strcmp(type, "FileLogger") == 0) {
        Logger *logger = (Logger *)malloc(sizeof(Logger));
        logger->log = logMessage;
        return logger;
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    Logger *logger = createLogger("FileLogger");
    if (logger != NULL) {
        int randomValue = rand() % 100;
        logger->log("Random Value: %d", randomValue);
        free(logger);
    }

    return 0;
}