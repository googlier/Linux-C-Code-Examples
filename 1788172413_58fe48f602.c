#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* instance = NULL;

FILE* getInstance() {
    if (instance == NULL) {
        instance = fopen("log.txt", "w");
        if (instance == NULL) {
            printf("Error opening file!\n");
            exit(1);
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        fclose(instance);
        instance = NULL;
    }
}

void logMessage(const char* message) {
    FILE* file = getInstance();
    fprintf(file, "%s\n", message);
    fflush(file);
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;
    logMessage("Random number generated: ");
    printf("%d\n", num);
    logMessage("Main function executed");
    freeInstance();
    return 0;
}