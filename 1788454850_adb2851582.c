#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Factory {
    void (*create)();
} Factory;

void createObject() {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

Factory* getFactory() {
    static Factory factory;
    factory.createObject = createObject;
    return &factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    factory->createObject();
    return 0;
}