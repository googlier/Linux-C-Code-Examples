#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* fileInstance = NULL;

FILE* getFileInstance() {
    if (fileInstance == NULL) {
        fileInstance = fopen("log.txt", "a+");
        if (fileInstance == NULL) {
            printf("Failed to create log file\n");
            exit(EXIT_FAILURE);
        }
    }
    return fileInstance;
}

void logMessage(const char* message) {
    FILE* file = getFileInstance();
    fprintf(file, "%s\n", message);
    fclose(file);
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    logMessage("Generated random number: ");
    printf("%d\n", randomNumber);
    return 0;
}