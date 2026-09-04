#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate and print a random number between 1 and 100 every second using the Singleton pattern

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    while (1) {
        singleton->data = rand() % 100 + 1;
        printf("Random Number: %d\n", singleton->data);
        sleep(1);
    }
    return 0;
}