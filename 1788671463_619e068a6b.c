#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
static FILE* instance = NULL;

FILE* getSingletonFile() {
    if (instance == NULL) {
        instance = fopen("output.txt", "w");
        if (instance == NULL) {
            printf("Failed to open file\n");
            exit(1);
        }
    }
    return instance;
}

void setSingletonFile(FILE* file) {
    if (instance != NULL) {
        fclose(instance);
    }
    instance = file;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void printToFile() {
    FILE* file = getSingletonFile();
    fprintf(file, "Printing to file\n");
}

void printToConsole() {
    printf("Printing to console\n");
}

Strategy* strategyList[] = { { printToFile }, { printToConsole } };
int strategyCount = sizeof(strategyList) / sizeof(strategyList[0]);

int main() {
    int choice = rand() % strategyCount;
    strategyList[choice].execute();
    return 0;
}