#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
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
    instance = NULL;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton* instance = getInstance(randomValue);
    printf("Initial value: %d\n", getValue(instance));

    setValue(instance, rand() % 100);
    printf("Updated value: %d\n", getValue(instance));

    freeInstance(instance);
    return 0;
}