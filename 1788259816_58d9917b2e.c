#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instances[MAX_INSTANCES] = {NULL};
    if (!instances[0]) {
        instances[0] = (Singleton*)malloc(sizeof(Singleton));
        instances[0]->value = value;
        instances[0]->instance = instances[0];
    }
    return instances[0];
}

// Singleton Pattern Usage
int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}