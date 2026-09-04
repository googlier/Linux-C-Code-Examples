#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory method design pattern
typedef struct {
    void (*create)(int data);
} Factory;

void createSingleton(Factory *factory, int data) {
    factory->create = getInstance;
    factory->create(data);
}

int main() {
    srand(time(NULL));
    Factory factory;
    int randomData = rand() % 100;

    createSingleton(&factory, randomData);

    Singleton *singleton = factory.create(randomData);
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}