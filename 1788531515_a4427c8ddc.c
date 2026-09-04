#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Factory {
    Singleton *(*createInstance)();
} Factory;

Factory* createFactory() {
    Factory *factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

int main() {
    srand(time(NULL));

    Factory *factory = createFactory();
    Singleton *singleton1 = factory->createInstance();
    Singleton *singleton2 = factory->createInstance();

    printf("Singleton1 value: %d\n", singleton1->value);
    printf("Singleton2 value: %d\n", singleton2->value);

    if (singleton1 == singleton2) {
        printf("Both singletons are the same instance\n");
    } else {
        printf("Singletons are different instances\n");
    }

    free(factory);
    free(singleton1);
    free(singleton2);

    return 0;
}