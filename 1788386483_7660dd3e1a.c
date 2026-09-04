#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = rand() % ARRAY_SIZE;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Factory {
    Singleton* (*createInstance)()();
} Factory;

Factory createFactory() {
    Factory factory;
    factory.createInstance = getInstance;
    return factory;
}

int main() {
    srand(time(0));

    Factory factory = createFactory();
    Singleton* singleton = factory.createInstance();

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % ARRAY_SIZE;
    }

    int count = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (array[i] == singleton->value) {
            count++;
        }
    }

    printf("Number of occurrences: %d\n", count);

    return 0;
}