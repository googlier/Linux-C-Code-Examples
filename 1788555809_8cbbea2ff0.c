#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE SingletonGetInstance()

typedef struct Singleton {
    int data;
    struct Singleton* (*getInstance)();
} Singleton;

Singleton* instance = NULL;

Singleton* SingletonGetInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->getInstance = SingletonGetInstance;
    }
    return instance;
}

// Problem: Generate a random number and print it

int main() {
    srand(time(NULL));
    printf("Random Number: %d\n", INSTANCE->data);
    return 0;
}