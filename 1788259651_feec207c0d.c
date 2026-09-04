#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static FILE* file = NULL;

FILE* getInstance() {
    if (file == NULL) {
        file = fopen("log.txt", "a");
        if (file == NULL) {
            printf("Error opening file\n");
            exit(1);
        }
    }
    return file;
}

// Factory Design Pattern
typedef struct {
    void (*logMessage)(const char*);
} Logger;

void fileLog(const char* message) {
    FILE* instance = getInstance();
    fprintf(instance, "%s\n", message);
}

Logger* getLogger() {
    static Logger logger = {fileLog};
    return &logger;
}

int main() {
    srand(time(NULL));

    int numbers[SIZE];
    for (int i = 0; i < SIZE; i++) {
        numbers[i] = rand() % 100;
    }

    Logger* logger = getLogger();
    logger->logMessage("Random numbers generated:");

    for (int i = 0; i < SIZE; i++) {
        logger->logMessage(numbers[i]);
    }

    return 0;
}