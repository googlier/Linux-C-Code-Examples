#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.data = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingleton() {
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);
}

Factory* getFactory() {
    static Factory factory;
    static int firstTime = 1;
    if (firstTime) {
        factory.create = createSingleton;
        firstTime = 0;
    }
    return &factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    factory->create();
    return 0;
}