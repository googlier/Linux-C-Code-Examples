#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonClassNamePtr Singleton*

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Problem: Generate a random number between 1 and 100, print it, and ensure it is a singleton instance

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    printf("Random Number: %d\n", singleton->value);
    return 0;
}