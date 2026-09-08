#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* logFile = NULL;

FILE* GetLogFile() {
    if (logFile == NULL) {
        logFile = fopen("log.txt", "w");
    }
    return logFile;
}

void LogMessage(const char* message) {
    FILE* file = GetLogFile();
    if (file != NULL) {
        fprintf(file, "%s\n", message);
        fclose(file);
    }
}

// Strategy Pattern
typedef void (*LogStrategy)(const char*);

void ConsoleLog(const char* message) {
    printf("%s\n", message);
}

void FileLog(const char* message) {
    LogMessage(message);
}

void SetLogStrategy(LogStrategy strategy) {
    LogStrategy* currentStrategy = (LogStrategy*)malloc(sizeof(LogStrategy));
    *currentStrategy = strategy;
    void (*logFunc)(const char*);
    logFunc = *currentStrategy;
    logFunc("Log strategy changed");
    free(currentStrategy);
}

int main() {
    srand(time(NULL));
    int logType = rand() % 2;

    LogStrategy strategy = (logType == 0) ? ConsoleLog : FileLog;
    SetLogStrategy(strategy);

    LogMessage("Test log message");

    return 0;
}