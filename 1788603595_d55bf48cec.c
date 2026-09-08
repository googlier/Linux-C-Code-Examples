#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    int* array;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.array == NULL) {
        instance.array = (int*)malloc(SIZE * sizeof(int));
        srand(time(0));
        for (int i = 0; i < SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        instance.count = 0;
    }
    return &instance;
}

void displayArray(Singleton* instance) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
}

int main() {
    Singleton* instance = getInstance();
    printf("Initial Array: ");
    displayArray(instance);

    instance->data = 42;
    printf("Data in Singleton: %d\n", instance->data);

    printf("Updated Array: ");
    displayArray(instance);

    return 0;
}