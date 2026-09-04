#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Method Pattern
typedef struct {
    int (*create) (int);
} FactoryMethod;

FactoryMethod *createFactory(int (*createFunction)(int)) {
    FactoryMethod *factory = (FactoryMethod *)malloc(sizeof(FactoryMethod));
    factory->create = createFunction;
    return factory;
}

int createSingletonInstance(int value) {
    return getInstance(value)->value;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    FactoryMethod *factory = createFactory(createSingletonInstance);
    int instance = factory->create(value);

    printf("Random Value: %d\n", value);
    printf("Singleton Instance: %d\n", instance);

    free(factory);
    return 0;
}