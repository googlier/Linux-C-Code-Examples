#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX 100

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if(instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = rand() % MAX;
    }
    return instance;
}

int getValue() {
    return getInstance()->value;
}

int main() {
    srand(time(0));
    printf("Random Value from Singleton: %d\n", getValue());
    printf("Random Value from Singleton again: %d\n", getValue());
    return 0;
}