#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance(int value) {
    static struct Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Factory {
    struct Singleton* (*createInstance)(int);
} Factory;

Factory createFactory() {
    Factory factory;
    factory.createInstance = getInstance;
    return factory;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Factory factory = createFactory();
    struct Singleton *singletonInstance = factory.createInstance(randomValue);
    printf("Singleton Value: %d\n", singletonInstance->value);
    return 0;
}