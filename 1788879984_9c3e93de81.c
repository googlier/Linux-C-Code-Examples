#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and return it
int generateRandomNumber() {
    srand(time(0));
    return rand() % 100 + 1;
}

int main() {
    Singleton* singletonInstance = getInstance();
    printf("Random Number: %d\n", singletonInstance->value);
    return 0;
}