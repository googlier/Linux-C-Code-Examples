#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    // Create instance using Singleton pattern
    int *number = getInstance();
    printf("Random number: %d\n", *number);

    // Free memory
    free(instance);

    return 0;
}