#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int *data;
    int size;
    int count;
} Singleton;

Singleton* getInstance(int size) {
    static Singleton *instance = NULL;
    if (instance == NULL && instance->count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(size * sizeof(int));
        instance->size = size;
        instance->count = 1;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(int size);
} FactoryMethod;

void createSingleton(int size) {
    getInstance(size);
}

FactoryMethod factory = {createSingleton};

int main() {
    srand(time(NULL));

    int size = rand() % 10 + 1;
    factory.create(size);

    Singleton *singleton = getInstance(size);
    for (int i = 0; i < size; i++) {
        singleton->data[i] = rand() % 100;
    }

    printf("Singleton data: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    return 0;
}