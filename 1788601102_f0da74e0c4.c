#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = 0;
    }
    return &instance;
}

void populateArray(Singleton *instance) {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        instance->data[i] = rand() % 100;
        instance->size++;
    }
}

int findMax(Singleton *instance) {
    int max = instance->data[0];
    for (int i = 1; i < instance->size; i++) {
        if (instance->data[i] > max) {
            max = instance->data[i];
        }
    }
    return max;
}

int main() {
    Singleton *instance = getInstance();
    populateArray(instance);
    int max = findMax(instance);
    printf("Max value in the array: %d\n", max);
    free(instance->data);
    return 0;
}