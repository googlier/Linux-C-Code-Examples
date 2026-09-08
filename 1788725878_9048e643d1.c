#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*generate)(int*);
} Factory;

void generateRandom(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
}

void generateSorted(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i * 10;
    }
}

Factory* getFactory(int type) {
    static Factory factory = {generateRandom};
    if (type == 1) {
        factory.generate = generateSorted;
    }
    return &factory;
}

int main() {
    Singleton* singleton = getInstance();
    singleton->value = 42;

    int array[ARRAY_SIZE];
    Factory* factory = getFactory(1);
    factory->generate(array);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}