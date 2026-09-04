#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Factory {
    int (*createInstance)();
} Factory;

Factory factory = {getInstance};

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Using Factory Pattern
    Singleton* singletonFactory = factory.createInstance();
    printf("Factory Value: %d\n", singletonFactory->value);

    return 0;
}