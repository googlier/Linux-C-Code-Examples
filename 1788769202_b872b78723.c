#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory() {
    static Factory factory;
    factory.create = getInstance;
    return &factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = createFactory();
    Singleton* instance = factory->create();
    printf("Singleton Data: %d\n", instance->data);

    return 0;
}