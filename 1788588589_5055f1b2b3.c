#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* s, int v) {
    s->value = v;
}

int getValue(Singleton* s) {
    return s->value;
}

// Problem: Generate a random number and store it in a Singleton instance
// and print the value.

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singletonInstance = getInstance();
    setValue(singletonInstance, randomValue);

    printf("Random value stored in Singleton: %d\n", getValue(singletonInstance));

    return 0;
}