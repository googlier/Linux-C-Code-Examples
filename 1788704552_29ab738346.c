#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instanceCount++;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = getInstance;
    return factory;
}

int main() {
    srand(time(0));
    Factory* factory = createFactory();
    Singleton* singleton = factory->create();
    printf("Random Value: %d\n", singleton->value);
    free(factory);
    free(singleton);
    return 0;
}