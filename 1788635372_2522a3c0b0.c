#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int count;
    struct Singleton *instance[MAX_INSTANCE];
} Singleton;

Singleton *Singleton getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(Singleton));
        instance->count = 0;
        for (int i = 0; i < MAX_INSTANCE; i++) {
            instance->instance[i] = NULL;
        }
    }
    return instance;
}

void Singleton setValue(int value) {
    Singleton *instance = getInstance();
    instance->value = value;
}

int Singleton getValue() {
    Singleton *instance = getInstance();
    return instance->value;
}

int Singleton getInstanceCount() {
    Singleton *instance = getInstance();
    return instance->count + 1;
}

void Singleton incrementInstance() {
    Singleton *instance = getInstance();
    instance->count++;
}

void Singleton resetInstance() {
    Singleton *instance = getInstance();
    free(instance);
    instance = NULL;
}

// Problem: Generate a random number and use it to set the value of a Singleton instance, then print the value and instance count
int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton setValue(randomValue);
    printf("Singleton Value: %d\n", Singleton.getValue());
    printf("Singleton Instance Count: %d\n", Singleton.getInstanceCount());
    Singleton.resetInstance();
    return 0;
}