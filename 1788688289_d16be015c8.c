#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static FILE* instance = NULL;

FILE* getInstance() {
    if (instance == NULL) {
        instance = fopen("log.txt", "a");
        if (instance == NULL) {
            printf("Failed to create file\n");
            exit(1);
        }
    }
    return instance;
}

void releaseInstance() {
    if (instance != NULL) {
        fclose(instance);
        instance = NULL;
    }
}

// Strategy Pattern
typedef void (*LogStrategy)(const char*);

void logToFile(const char* message) {
    FILE* file = getInstance();
    fprintf(file, "%s\n", message);
    releaseInstance();
}

void logToConsole(const char* message) {
    printf("%s\n", message);
}

LogStrategy getStrategy(const char* mode) {
    if (mode[0] == 'f') {
        return logToFile;
    } else {
        return logToConsole;
    }
}

int main() {
    srand(time(0));
    const char* modes[] = {"file", "console"};
    int modeIndex = rand() % 2;
    LogStrategy strategy = getStrategy(modes[modeIndex]);

    const char* messages[] = {"Error: File not found", "Warning: Low disk space", "Info: Process completed"};
    int messageIndex = rand() % 3;

    strategy(messages[messageIndex]);

    return 0;
}