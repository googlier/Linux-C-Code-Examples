#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory factory = {
    .createInstance = getInstance
};

// Problem: Generate a random integer between 1 and 100 and store it in a singleton instance using the Singleton and Factory Method patterns.

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100 + 1;
    getInstance()->value = randomValue;
    printf("Random value: %d\n", getInstance()->value);
    return 0;
}