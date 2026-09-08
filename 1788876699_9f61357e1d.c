#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100

typedef struct Singleton {
    int value;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    free(instance);
    instance = NULL;
}

// Problem: Generate and display a random number between 1 and 100
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->value);
    freeInstance();
    return 0;
}