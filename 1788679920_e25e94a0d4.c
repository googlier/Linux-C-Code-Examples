#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int *data;
    int size;
    struct Singleton *instance;
} Singleton;

Singleton* getSingleton() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        instance->size = ARRAY_SIZE;
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Design Pattern
typedef struct Factory {
    struct Singleton *(*createSingleton)();
} Factory;

Factory factory = {
    .createSingleton = getSingleton
};

int main() {
    srand(time(NULL));
    Singleton *singleton = factory.createSingleton();
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
    free(singleton->data);
    free(singleton);
    return 0;
}