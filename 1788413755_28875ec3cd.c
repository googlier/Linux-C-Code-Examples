#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

void setValue(int value) {
    getInstance()->value = value;
}

int getValue() {
    return getInstance()->value;
}

void cleanup() {
    Singleton *instance = getInstance();
    if (instance->instance == instance) {
        free(instance);
    }
}

int main() {
    srand(time(0));
    setValue(42);
    printf("Value: %d\n", getValue());
    cleanup();
    return 0;
}