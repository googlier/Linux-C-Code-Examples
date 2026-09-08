#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern to ensure only one instance of the Logger is created
struct Logger {
    FILE* logFile;
    struct Logger* instance;
};

struct Logger* Logger getInstance() {
    static struct Logger instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.logFile = fopen("log.txt", "w");
    }
    return instance.instance;
}

void logMessage(char* message) {
    struct Logger* logger = getInstance();
    fprintf(logger->logFile, "%s\n", message);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    logMessage("Random value generated: ");
    logMessage(strcat(strcat(strcat("", itoa(randomValue, (char*)malloc(sizeof(int), 10))), "\n"), ""));
    return 0;
}