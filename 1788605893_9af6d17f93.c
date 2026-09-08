#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct _Singleton {
    int value;
    struct _Singleton* instance;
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

// Problem: Implement a function that generates a random number between 1 and 100 and returns it.

int generateRandomNumber() {
    srand(time(NULL));
    return rand() % 100 + 1;
}

int main() {
    Singleton* singletonInstance = getInstance();
    printf("Singleton Instance Value: %d\n", singletonInstance->value);
    printf("Random Number: %d\n", generateRandomNumber());
    return 0;
}