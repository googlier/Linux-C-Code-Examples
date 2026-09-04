#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* instance = NULL;

// Singleton Instance Creation
FILE* getInstance() {
    if (instance == NULL) {
        instance = fopen("log.txt", "a");
    }
    return instance;
}

// Singleton Instance Cleanup
void freeInstance() {
    if (instance != NULL) {
        fclose(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;

    FILE* logFile = getInstance();
    fprintf(logFile, "Random Number: %d\n", randomNumber);
    freeInstance();

    return 0;
}