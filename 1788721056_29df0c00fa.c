#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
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

// Factory method
typedef struct {
    void (*create)();
} FactoryMethod;

FactoryMethod* createFactoryMethod() {
    FactoryMethod* factory = malloc(sizeof(FactoryMethod));
    factory->create = getInstance;
    return factory;
}

int main() {
    srand(time(NULL));

    FactoryMethod* factory = createFactoryMethod();
    Singleton* instance = factory->create();

    printf("Random value: %d\n", instance->value);

    free(factory);

    return 0;
}