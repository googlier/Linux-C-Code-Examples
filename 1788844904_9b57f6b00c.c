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
        instance->value = rand() % 100;
    }
    return instance;
}

// Problem: Generate a random number and display it using the Singleton pattern

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random value: %d\n", singleton->value);
    return 0;
}