#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance(int value) {
    if (instance == NULL && instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instanceCount++;
    }
    return instance;
}

// Problem: Implement a function to generate a random number between a given range and store it in a Singleton instance
int main() {
    srand(time(0));
    int min = 10, max = 100;
    int randomNumber = (rand() % (max - min + 1)) + min;
    getInstance(randomNumber)->value = randomNumber;
    printf("Random Number: %d\n", getInstance(randomNumber)->value);
    return 0;
}