#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* instance = NULL;

FILE* getInstance() {
    if (instance == NULL) {
        instance = fopen("log.txt", "w");
        if (instance == NULL) {
            perror("Failed to open file");
            exit(EXIT_FAILURE);
        }
    }
    return instance;
}

void logMessage(const char* message) {
    FILE* file = getInstance();
    fprintf(file, "%s\n", message);
    fclose(file);
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    if (random_number % 2 == 0) {
        logMessage("Even number generated");
    } else {
        logMessage("Odd number generated");
    }

    return 0;
}