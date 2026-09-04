#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int* data;
    int size;
    int* (*addElement)(struct Singleton*, int);
    void (*printData)(struct Singleton*);
} Singleton;

Singleton* singletonInstance = NULL;

int* addElement(Singleton* instance, int value) {
    if (instance->size >= ARRAY_SIZE) {
        printf("Array is full\n");
        return instance->data;
    }
    instance->data[instance->size++] = value;
    return instance->data;
}

void printData(Singleton* instance) {
    printf("Data in array: ");
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        singletonInstance->size = 0;
        singletonInstance->addElement = addElement;
        singletonInstance->printData = printData;
    }
    return singletonInstance;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();

    for (int i = 0; i < 150; i++) {
        instance->addElement(instance, rand() % 100);
    }

    instance->printData(instance);

    free(instance->data);
    free(instance);

    return 0;
}