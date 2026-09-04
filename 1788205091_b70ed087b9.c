#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate a random number and print it using the Singleton pattern

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    printf("Random Number: %d\n", singleton->data);
    return 0;
}