#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate a random number and store it in a singleton instance
int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singletonInstance = getInstance(randomValue);
    printf("Random Value: %d\n", singletonInstance->value);
    return 0;
}