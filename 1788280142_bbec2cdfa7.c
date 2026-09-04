#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.value = rand();
        initialized = 1;
    }
    return &instance;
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

// Usage
int main() {
    Factory* factory = createFactory();
    Singleton* singleton = factory->create();
    printf("Singleton value: %d\n", singleton->value);
    free(factory);
    return 0;
}