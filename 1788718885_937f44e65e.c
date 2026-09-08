#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static int *instance = NULL;

int* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
        instance_count++;
    }
    return instance;
}

void freeInstance() {
    if (instance) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Generate a random number and provide a way to get the same random number repeatedly

int main() {
    srand(time(NULL));
    int *randomNumber = getInstance();
    printf("Random Number: %d\n", *randomNumber);

    // Reuse the same instance to get the same random number
    printf("Random Number (reused): %d\n", *randomNumber);

    freeInstance();
    return 0;
}