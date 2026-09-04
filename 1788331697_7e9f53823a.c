#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Factory {
    void (*create)(int);
} Factory;

void createSingleton(int value) {
    getInstance(value);
}

Factory* getFactory() {
    static Factory factory = { .create = createSingleton };
    return &factory;
}

// Problem: Generate a random number and create a singleton instance with it.
int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    Factory* factory = getFactory();
    factory->create(randomNumber);
    printf("Singleton data: %d\n", getInstance(0)->data);
    return 0;
}