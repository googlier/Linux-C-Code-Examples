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

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance->size = ARRAY_SIZE;
        srand(time(NULL));
        for(int i = 0; i < ARRAY_SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Factory {
    Singleton *(*createInstance)();
} Factory;

Factory *factory = (Factory*)malloc(sizeof(Factory));
factory->createInstance = getInstance;

int main() {
    Singleton *singleton = factory->createInstance();
    printf("Random numbers: ");
    for(int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
    return 0;
}