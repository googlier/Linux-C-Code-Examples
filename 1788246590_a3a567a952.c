#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate a random number and store it in the Singleton instance

int main() {
    srand(time(0));
    getInstance()->data = rand() % 100;
    printf("Random Number: %d\n", getInstance()->data);
    return 0;
}