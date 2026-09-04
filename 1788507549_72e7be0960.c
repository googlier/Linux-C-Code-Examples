#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand();
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

int main() {
    srand(time(0));
    Factory* factory = createFactory();
    Singleton* instance = factory->createInstance();
    printf("Singleton Value: %d\n", instance->value);
    free(factory);
    return 0;
}