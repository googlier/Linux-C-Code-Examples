#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Factory {
    void (*create)(int);
} Factory;

void createNumber(int num) {
    Singleton* instance = getInstance();
    instance->data = num;
}

Factory* getFactory() {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->create = createNumber;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    int randomNum = rand() % ARRAY_SIZE;
    Factory* factory = getFactory();
    factory->create(randomNum);

    Singleton* instance = getInstance();
    printf("Random Number Generated: %d\n", instance->data);

    return 0;
}