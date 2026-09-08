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
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100, and use the Singleton Design Pattern to ensure only one instance of the number is created.

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->data);
    return 0;
}