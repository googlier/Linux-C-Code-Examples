#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Factory Pattern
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
    int randomData = rand() % 100;
    Singleton* singleton = factory->createInstance(randomData);
    printf("Singleton data: %d\n", singleton->data);
    free(singleton);
    free(factory);
    return 0;
}