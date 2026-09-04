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
        instance->instance = instance;
        srand(time(NULL));
        instance->value = rand() % 100;
    }
    return instance;
}

int getValue() {
    Singleton* instance = getInstance();
    return instance->value;
}

// Problem: Generate and print a random number between 1 and 100
int main() {
    int randomValue = getValue();
    printf("Random Number: %d\n", randomValue);
    return 0;
}