#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getRandomValue)();
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->getRandomValue = (int(*)())rand;
        srand(time(NULL));
    }
    return singletonInstance;
}

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    Singleton* singleton = getInstance();
    int randomValue = (*singleton->getRandomValue)() % 100 + 1;
    printf("Random Number: %d\n", randomValue);
    return 0;
}