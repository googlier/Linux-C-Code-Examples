#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static FILE* instance = NULL;

FILE* getInstance() {
    if (instance == NULL) {
        instance = fopen("log.txt", "w");
    }
    return instance;
}

void logMessage(const char* message) {
    FILE* file = getInstance();
    if (file != NULL) {
        fprintf(file, "%s\n", message);
        fclose(file);
    }
}

int main() {
    srand(time(NULL));

    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    int sum = 0;
    for (int i = 0; i < SIZE; i++) {
        sum += array[i];
    }

    logMessage("Array Sum: ");
    logMessage((char*)itoa(sum, (char*)malloc(12), 10));

    return 0;
}