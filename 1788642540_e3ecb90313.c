#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* instance = NULL;

FILE* getInstance() {
    if (instance == NULL) {
        instance = fopen("example.log", "w");
        if (instance == NULL) {
            perror("Failed to create file");
            exit(EXIT_FAILURE);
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

void logMessage(const char* message) {
    FILE* file = getInstance();
    fprintf(file, "%s\n", message);
    releaseInstance();
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    char message[20];
    snprintf(message, sizeof(message), "Random Number: %d", randomNumber);
    logMessage(message);
    return 0;
}