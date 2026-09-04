#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int*);
} Factory;

void createInt(int* value) {
    *value = rand() % 100;
}

Factory* getFactory() {
    static Factory factory = {createInt};
    return &factory;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Factory* factory = getFactory();
    int value;
    factory->create(&value);
    printf("Factory Created Value: %d\n", value);

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        factory->create(&array[i]);
    }

    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += array[i];
    }

    printf("Sum of Array Elements: %d\n", sum);

    return 0;
}