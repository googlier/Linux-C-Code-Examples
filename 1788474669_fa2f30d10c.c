#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;  // Initialize with a random number between 0 and 99
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    int* singletonInstance = getInstance();
    printf("Singleton Instance Value: %d\n", *singletonInstance);

    freeInstance();

    return 0;
}