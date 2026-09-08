#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int value;
    struct Singleton *instance;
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

// Factory Pattern Implementation
typedef struct Factory {
    void (*create)(int);
} Factory;

void createSingleton(Factory* factory, int value) {
    Singleton* instance = getInstance();
    instance->value = value;
}

Factory createFactory() {
    Factory factory = {createSingleton};
    return factory;
}

int main() {
    srand(time(NULL));
    Factory factory = createFactory();
    factory.create(42);
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
    return 0;
}