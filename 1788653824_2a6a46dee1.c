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
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        instance.data = 0;
        initialized = 1;
    }
    return &instance;
}

void displayArray(Singleton *instance) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
}

void updateData(Singleton *instance, int newData) {
    instance->data = newData;
}

int main() {
    srand(time(NULL));
    Singleton *instance = getInstance();
    displayArray(instance);
    updateData(instance, 42);
    printf("Updated Data: %d\n", instance->data);
    free(instance->array);
    return 0;
}