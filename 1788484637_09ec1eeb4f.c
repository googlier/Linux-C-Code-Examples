#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *singletonInstance = NULL;
int instanceCount = 0;

Singleton* getInstance(int size) {
    if (singletonInstance == NULL && instanceCount < MAX_INSTANCES) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->data = (int*)malloc(size * sizeof(int));
        singletonInstance->size = size;
        instanceCount++;
    }
    return singletonInstance;
}

void freeInstance() {
    if (singletonInstance != NULL) {
        free(singletonInstance->data);
        free(singletonInstance);
        singletonInstance = NULL;
    }
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    Singleton *instance = getInstance(size);

    for (int i = 0; i < instance->size; i++) {
        instance->data[i] = rand() % 100;
    }

    printf("Singleton Data: ");
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");

    freeInstance();

    return 0;
}