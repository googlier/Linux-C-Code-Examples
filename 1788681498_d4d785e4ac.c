#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void setValue(int val) {
    getInstance()->value = val;
}

int getValue() {
    return getInstance()->value;
}

void freeInstance() {
    Singleton *instance = getInstance();
    if (instance != NULL) {
        free(instance);
        getInstance()->instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    printf("Initial Value: %d\n", getValue());

    setValue(42);
    printf("Updated Value: %d\n", getValue());

    freeInstance();

    return 0;
}