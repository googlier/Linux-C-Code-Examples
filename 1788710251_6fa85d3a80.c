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

void setValue(int val) {
    getInstance()->value = val;
}

int getValue() {
    return getInstance()->value;
}

// Problem: Implement a program that generates a random number, stores it in a Singleton instance, and allows retrieval of this number.

int main() {
    srand(time(NULL));
    setValue(rand() % 1000);
    printf("Random number: %d\n", getValue());
    return 0;
}