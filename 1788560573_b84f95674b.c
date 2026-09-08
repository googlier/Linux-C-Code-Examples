#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton*

typedef struct Singleton {
    int data;
    INSTANCE instance;
} Singleton;

INSTANCE getInstance() {
    static INSTANCE instance = NULL;
    if (instance == NULL) {
        instance = (INSTANCE)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance(INSTANCE instance) {
    free(instance);
}

int main() {
    srand(time(NULL));

    INSTANCE instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    freeInstance(instance);

    return 0;
}