#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

void setSingletonData(Singleton* instance, int value) {
    instance->data = value;
}

int getSingletonData(Singleton* instance) {
    return instance->data;
}

void freeSingleton(Singleton* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = getInstance(randomValue);
    printf("Initial value: %d\n", getSingletonData(singleton));

    setSingletonData(singleton, 42);
    printf("Updated value: %d\n", getSingletonData(singleton));

    freeSingleton(singleton);
    return 0;
}