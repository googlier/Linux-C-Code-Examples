#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and print it only once

int main() {
    srand(time(0));
    int randomNum = (rand() % 100) + 1;
    Singleton *singleton = getInstance(randomNum);
    printf("Random Number: %d\n", singleton->value);
    return 0;
}