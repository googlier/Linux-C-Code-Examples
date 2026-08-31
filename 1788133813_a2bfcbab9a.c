```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE *logFile = NULL;

FILE* getLogFile() {
    if (logFile == NULL) {
        logFile = fopen("app.log", "w");
    }
    return logFile;
}

// Factory Design Pattern
typedef struct {
    void (*log)(const char* message);
} Logger;

Logger createLogger() {
    Logger logger = { getLogFile };
    return logger;
}

// Strategy Design Pattern
void logToFile(const char* message) {
    FILE* file = getLogFile();
    if (file != NULL) {
        fprintf(file, "%s\n", message);
        fclose(file);
    }
}

void logToConsole(const char* message) {
    printf("%s\n", message);
}

typedef void (*LogStrategy) (const char* message);

typedef struct {
    LogStrategy strategy;
} LogContext;

void setLogStrategy(LogContext* context, LogStrategy strategy) {
    context->strategy = strategy;
}

void executeLog(LogContext* context, const char* message) {
    context->strategy(message);
}

int main() {
    srand(time(NULL));

    Logger logger = createLogger();
    LogContext context;
    setLogStrategy(&context, logToFile);

    for (int i = 0; i < 5; i++) {
        executeLog(&context, "Log message: iteration");
    }

    setLogStrategy(&context, logToConsole);

    for (int i = 0; i < 5; i++) {
        executeLog(&context, "Log message: console");
    }

    return 0;
}
```