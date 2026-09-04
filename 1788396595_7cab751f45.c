#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* instance = NULL;

FILE* getSingletonFile() {
    if (instance == NULL) {
        instance = fopen("log.txt", "w");
        if (instance == NULL) {
            printf("Failed to open file\n");
            exit(EXIT_FAILURE);
        }
    }
    return instance;
}

void logMessage(const char* message) {
    FILE* file = getSingletonFile();
    fprintf(file, "%s\n", message);
    fclose(file);
}

int main() {
    srand(time(0));
    int numLogs = rand() % 10 + 1;
    for (int i = 0; i < numLogs; i++) {
        int randomNumber = rand() % 100 + 1;
        char message[50];
        sprintf(message, "Log entry %d: Random number is %d", i + 1, randomNumber);
        logMessage(message);
    }
    return 0;
}