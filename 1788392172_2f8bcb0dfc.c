#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getRandomValue)();
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->getRandomValue = getRandomValue;
        srand(time(NULL));
        instance->value = rand();
    }
    return instance;
}

int getRandomValue() {
    return rand();
}

// Problem: Generate a random number and print it using the Singleton pattern

int main() {
    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->getRandomValue());
    return 0;
}