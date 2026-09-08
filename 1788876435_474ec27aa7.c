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

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* getFactory(int type) {
    static Factory factories[2] = {
        {getInstance}, // Factory for Singleton
        {NULL}         // Placeholder for other types
    };
    return &factories[type];
}

int main() {
    srand(time(NULL));
    int type = rand() % 2; // Randomly choose between 0 and 1
    Factory* factory = getFactory(type);

    if (factory->createInstance != NULL) {
        Singleton* instance = factory->createInstance();
        instance->value = rand() % 100;
        printf("Singleton value: %d\n", instance->value);
    } else {
        printf("Factory type not supported\n");
    }

    return 0;
}