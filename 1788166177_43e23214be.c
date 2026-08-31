#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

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

void printSingletonValue() {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));

    printSingletonValue();
    printSingletonValue();

    return 0;
}