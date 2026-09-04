#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Pattern
typedef struct {
    int data;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->array = (int*)malloc(SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance->array[i] = rand() % 100;
        }
    }
    return instance;
}

void updateData(int value) {
    Singleton* instance = getInstance();
    instance->data = value;
}

int getData() {
    Singleton* instance = getInstance();
    return instance->data;
}

int getArrayValue(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < SIZE) {
        return instance->array[index];
    }
    return -1;
}

void freeInstance() {
    Singleton* instance = getInstance();
    free(instance->array);
    free(instance);
}

int main() {
    updateData(42);
    printf("Data: %d\n", getData());
    printf("Array Value at index 5: %d\n", getArrayValue(5));
    freeInstance();
    return 0;
}