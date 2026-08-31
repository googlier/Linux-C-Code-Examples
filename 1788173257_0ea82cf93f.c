#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* instance = NULL;

FILE* getInstance() {
    if (instance == NULL) {
        instance = fopen("log.txt", "a");
        if (instance == NULL) {
            printf("Error opening file!\n");
            exit(1);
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
    int randomNumber = rand() % 100;
    logMessage("Generated random number: ");
    printf("%d\n", randomNumber);
    return 0;
}