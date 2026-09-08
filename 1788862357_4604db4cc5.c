#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

void freeInstance(Singleton* instance) {
    free(instance);
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Initial value: %d\n", getValue(singleton));

    setValue(singleton, 42);
    printf("Updated value: %d\n", getValue(singleton));

    freeInstance(singleton);
    return 0;
}