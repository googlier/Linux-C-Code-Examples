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

void setValue(Singleton* singleton, int value) {
    singleton->value = value;
}

int getValue(Singleton* singleton) {
    return singleton->value;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    setValue(singleton, 42);
    printf("Singleton Value: %d\n", getValue(singleton));
    return 0;
}