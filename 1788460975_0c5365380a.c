#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Method Pattern
typedef struct {
    void (*createInstance)(void);
} FactoryMethod;

void createSingletonInstance(void) {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

FactoryMethod* createFactoryMethod(void) {
    FactoryMethod* factory = (FactoryMethod*)malloc(sizeof(FactoryMethod));
    factory->createInstance = createSingletonInstance;
    return factory;
}

int main() {
    srand(time(NULL));

    FactoryMethod* factory = createFactoryMethod();
    factory->createInstance();
    factory->createInstance();

    free(factory);

    return 0;
}