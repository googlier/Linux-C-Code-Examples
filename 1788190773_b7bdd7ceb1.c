#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    int (*create)(int, int);
} Factory;

Factory* getFactory() {
    static Factory factory;
    if (factory.create == NULL) {
        factory.create = (int (*)(int, int))malloc(sizeof(int (*)(int, int)));
        factory.create = (int (*)(int, int))(&add);
    }
    return &factory;
}

int add(int a, int b) {
    return a + b;
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    Factory *factory = getFactory();

    int result = factory->create(singleton->data[0], singleton->data[1]);

    printf("Result: %d\n", result);

    return 0;
}