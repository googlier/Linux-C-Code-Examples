#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int);
} Factory;

void createSingletonInstance(int value) {
    getInstance(value);
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(NULL));
    int randomValue = rand() % ARRAY_SIZE;

    factory.create(randomValue);

    Singleton* singletonInstance = getInstance(randomValue);
    printf("Singleton data: %d\n", singletonInstance->data);

    return 0;
}