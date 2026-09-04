#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int data;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->array[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Pattern
typedef struct {
    int (*create) (int);
} Factory;

int createEven(int num) {
    return num * 2;
}

int createOdd(int num) {
    return num * 3;
}

Factory* getFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (type == 0) {
        factory->create = createEven;
    } else {
        factory->create = createOdd;
    }
    return factory;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Factory* factory = getFactory(1);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Processed Array[%d]: %d\n", i, factory->create(singleton->array[i]));
    }

    free(singleton->array);
    free(singleton);
    free(factory);

    return 0;
}