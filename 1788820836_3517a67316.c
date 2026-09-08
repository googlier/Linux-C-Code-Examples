#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory design pattern implementation
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory(int (*createInstance)()) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = createInstance;
    return factory;
}

int createSingleton() {
    return getInstance()->value;
}

int main() {
    Factory* factory = createFactory(createSingleton);
    int value = factory->create();
    printf("Random value: %d\n", value);
    free(factory);
    return 0;
}