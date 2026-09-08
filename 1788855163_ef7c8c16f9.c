#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    void (*create)(int*);
} Factory;

void createEven(int* array) {
    for(int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = 2 * i;
    }
}

void createOdd(int* array) {
    for(int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = 2 * i + 1;
    }
}

Factory* getFactory() {
    static Factory factory;
    factory.create = rand() % 2 ? createEven : createOdd;
    return &factory;
}

int main() {
    srand(time(0));
    int array[ARRAY_SIZE];
    Factory* factory = getFactory();
    factory->create(array);
    Singleton* singleton = getInstance();
    singleton->value = array[ARRAY_SIZE - 1];
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}