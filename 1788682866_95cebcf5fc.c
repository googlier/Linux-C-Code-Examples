#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* singletonFile = NULL;

FILE* getInstance() {
    if (singletonFile == NULL) {
        singletonFile = fopen("log.txt", "w");
    }
    return singletonFile;
}

void releaseInstance() {
    if (singletonFile != NULL) {
        fclose(singletonFile);
        singletonFile = NULL;
    }
}

void logMessage(const char* message) {
    FILE* file = getInstance();
    fprintf(file, "%s\n", message);
    fflush(file);
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    logMessage("Random Number Generated: ");
    printf("Random Number Generated: %d\n", randomNumber);
    logMessage("Program Ended");
    releaseInstance();
    return 0;
}