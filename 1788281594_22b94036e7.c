#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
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

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

// Problem: Generate a random number and store it as the value in a Singleton instance

int main() {
    srand(time(0));
    int randomValue = rand();
    Singleton* singletonInstance = getInstance(randomValue);
    setValue(singletonInstance, randomValue);
    printf("Random Value stored in Singleton: %d\n", getValue(singletonInstance));
    return 0;
}