#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and print it using the Singleton pattern

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100 + 1;
    Singleton* singleton = getInstance(randomValue);
    printf("Random Number: %d\n", singleton->value);
    return 0;
}