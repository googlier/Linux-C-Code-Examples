#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* createFactory() {
    static Factory factory = { .createInstance = getInstance };
    return &factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = createFactory();
    Singleton* instance = factory->createInstance();

    printf("Random value: %d\n", instance->value);

    return 0;
}