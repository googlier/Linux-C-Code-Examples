#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int* data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Design Pattern
typedef struct Factory {
    Singleton* (*createInstance)();
} Factory;

void registerFactory(Factory* factory) {
    static Factory* instance = NULL;
    if (instance == NULL) {
        instance = factory;
    }
}

Singleton* createSingleton() {
    return getInstance();
}

Factory factory = {createSingleton};
registerFactory(&factory);

int main() {
    Singleton* singleton = factory.createInstance();
    printf("Random Number: %d\n", singleton->data[rand() % ARRAY_SIZE]);
    return 0;
}