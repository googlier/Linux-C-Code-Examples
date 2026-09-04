#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createSingletonFactory(Factory* factory) {
    factory->create = getInstance;
}

int main() {
    srand(time(0));

    Factory factory;
    createSingletonFactory(&factory);

    Singleton* singleton = factory.create();
    printf("Random Data: %d\n", singleton->data);

    return 0;
}