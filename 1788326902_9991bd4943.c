#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Creator {
    Singleton* (*create)();
} Creator;

Creator* createFactory() {
    Creator* factory = (Creator*)malloc(sizeof(Creator));
    factory->create = getInstance;
    return factory;
}

int main() {
    srand(time(0));
    Creator* factory = createFactory();
    Singleton* singleton1 = factory->create();
    Singleton* singleton2 = factory->create();
    printf("Singleton1 Value: %d\n", singleton1->value);
    printf("Singleton2 Value: %d\n", singleton2->value);
    if (singleton1 == singleton2) {
        printf("Singleton instances are the same\n");
    } else {
        printf("Singleton instances are different\n");
    }
    free(factory);
    free(singleton1);
    free(singleton2);
    return 0;
}