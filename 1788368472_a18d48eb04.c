#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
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

void setValue(int value) {
    getInstance()->value = value;
}

int getValue() {
    return getInstance()->value;
}

void destroyInstance() {
    Singleton* instance = getInstance();
    if (instance != NULL) {
        free(instance);
        getInstance()->instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    setValue(42);
    printf("Value: %d\n", getValue());
    destroyInstance();
    return 0;
}