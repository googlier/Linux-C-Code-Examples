#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int);
} Factory;

void createIntInstance(int data) {
    Singleton* instance = getInstance();
    instance->data = data;
}

Factory* getFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = createIntInstance;
    return factory;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    Factory* factory = getFactory();
    factory->create(randomData);

    Singleton* instance = getInstance();
    printf("Random Data: %d\n", instance->data);

    free(factory);
    return 0;
}