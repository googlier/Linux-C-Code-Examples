#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Method Pattern
typedef struct Factory {
    Singleton* (*create)();
} Factory;

Factory* getFactory() {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->create = getInstance;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    Singleton* singleton1 = factory->create();
    Singleton* singleton2 = factory->create();

    printf("Singleton1 data: %d\n", singleton1->data);
    printf("Singleton2 data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both are the same instance\n");
    } else {
        printf("Different instances\n");
    }

    free(singleton1);
    free(singleton2);
    free(factory);

    return 0;
}