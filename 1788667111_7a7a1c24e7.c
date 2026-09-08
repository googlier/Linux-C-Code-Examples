#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern to create a single instance of a logger
static struct Logger* loggerInstance = NULL;

struct Logger {
    FILE* file;
};

struct Logger* getLogger() {
    if (loggerInstance == NULL) {
        loggerInstance = (struct Logger*)malloc(sizeof(struct Logger));
        loggerInstance->file = fopen("log.txt", "w");
    }
    return loggerInstance;
}

void logMessage(const char* message) {
    struct Logger* logger = getLogger();
    fprintf(logger->file, "%s\n", message);
    fclose(logger->file);
}

void generateRandomArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int array[SIZE];
    generateRandomArray(array, SIZE);
    printArray(array, SIZE);

    logMessage("Random array generated and printed");

    return 0;
}