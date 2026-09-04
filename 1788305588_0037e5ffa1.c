#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Factory {
    Singleton* (*createSingleton)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createSingleton = getInstance;
    return factory;
}

int main() {
    srand(time(0));
    Factory* factory = createFactory();
    Singleton* singleton = factory->createSingleton();
    printf("Singleton data: %d\n", singleton->data);
    free(factory);
    free(singleton);
    return 0;
}