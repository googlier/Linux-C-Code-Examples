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
    }
    return instance;
}

void setValue(int value) {
    getInstance()->value = value;
}

int getValue() {
    return getInstance()->value;
}

int main() {
    srand(time(0));
    printf("Initial Value: %d\n", getValue());

    setValue(42);
    printf("Updated Value: %d\n", getValue());

    Singleton *instance = getInstance();
    printf("Value via instance: %d\n", instance->value);

    return 0;
}