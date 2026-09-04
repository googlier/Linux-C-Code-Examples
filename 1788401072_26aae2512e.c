#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)(int);
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory();
    int data = rand() % 100;
    Singleton* instance = factory->createInstance(data);
    printf("Singleton data: %d\n", instance->data);
    free(factory);
    return 0;
}