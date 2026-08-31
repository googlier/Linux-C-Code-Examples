#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL && MAX_INSTANCE > 0) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        MAX_INSTANCE--;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton object.

int main() {
    srand(time(NULL));
    Singleton* mySingleton = getInstance();
    printf("Random Number: %d\n", mySingleton->value);
    return 0;
}