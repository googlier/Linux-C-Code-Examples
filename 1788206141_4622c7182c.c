#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Factory pattern interface
typedef struct Factory {
    void* (*create)(void);
} Factory;

// Concrete factory for integers
typedef struct IntFactory {
    Factory base;
    int value;
} IntFactory;

// Factory method for creating integers
void* intFactoryCreate(void) {
    IntFactory* factory = (IntFactory*)malloc(sizeof(IntFactory));
    factory->base.create = intFactoryCreate;
    factory->value = rand() % MAX_NUM;
    return factory;
}

// Singleton pattern implementation
typedef struct Singleton {
    int value;
    Singleton* instance;
} Singleton;

// Singleton instance
Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % MAX_NUM;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    // Create a factory for integers
    Factory* intFactory = (Factory*)intFactoryCreate();

    // Create a singleton instance
    Singleton* singleton = getInstance();

    printf("Random integer from factory: %d\n", ((IntFactory*)intFactory)->value);
    printf("Random integer from singleton: %d\n", singleton->value);

    return 0;
}