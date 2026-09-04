#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % MAX_VALUE;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and ensure it's unique within a session

int main() {
    srand(time(NULL)); // Seed for random number generation

    int* randomNumber = getInstance();
    printf("Random Number: %d\n", *randomNumber);

    destroyInstance(); // Clean up

    return 0;
}