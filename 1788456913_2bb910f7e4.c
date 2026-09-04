#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int* (*getInstance)();
} Singleton;

Singleton* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->getInstance = getInstance;
    }
    return &instance->data;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    int* data = getInstance();
    printf("Singleton Data: %d\n", *data);

    destroyInstance();

    return 0;
}