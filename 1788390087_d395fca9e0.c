#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    int *array;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->array = (int *)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->array[i] = rand() % 100;
        }
        instance->data = 0;
    }
    return instance;
}

void displayArray() {
    Singleton *instance = getInstance();
    printf("Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
}

void updateData(int value) {
    Singleton *instance = getInstance();
    instance->data = value;
}

int getData() {
    Singleton *instance = getInstance();
    return instance->data;
}

int main() {
    displayArray();
    updateData(42);
    printf("Updated Data: %d\n", getData());
    return 0;
}