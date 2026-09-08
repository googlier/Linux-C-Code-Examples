#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Factory {
    void (*create)();
} Factory;

void createIntValue() {
    Singleton *singleton = getInstance();
    singleton->value = rand() % 100;
}

Factory* getFactory() {
    static Factory factory = {createIntValue};
    return &factory;
}

int main() {
    srand(time(NULL));

    Factory *factory = getFactory();
    factory->create();

    Singleton *singleton = getInstance();
    printf("Random Value: %d\n", singleton->value);

    return 0;
}