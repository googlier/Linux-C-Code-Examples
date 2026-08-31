#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Factory {
    int (*create)(int);
} Factory;

int createValue(int value) {
    return value;
}

void registerFactory(Factory* factory, int (*create)(int)) {
    factory->create = create;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    Factory factory;
    registerFactory(&factory, createValue);
    int randomValue = factory.create(rand() % 100);
    printf("Factory Value: %d\n", randomValue);

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += array[i];
    }

    printf("Sum of Array Elements: %d\n", sum);

    return 0;
}