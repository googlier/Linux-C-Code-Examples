#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
    int count;
    int index;
} Singleton;

Singleton *singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->data = (int*)malloc(sizeof(int) * MAX_INSTANCES);
        singletonInstance->size = MAX_INSTANCES;
        singletonInstance->count = 0;
        singletonInstance->index = -1;
    }
    return singletonInstance;
}

void addElement(Singleton *instance, int value) {
    if (instance->count < instance->size) {
        instance->data[instance->count++] = value;
    }
}

void printElements(Singleton *instance) {
    printf("Elements: ");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Singleton *instance = getInstance();
    for (int i = 0; i < 10; i++) {
        addElement(instance, rand() % 100);
    }
    printElements(instance);
    free(instance->data);
    free(instance);
    return 0;
}