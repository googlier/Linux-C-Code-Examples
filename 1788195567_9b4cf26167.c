#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton pattern
typedef struct {
    int value;
    int* array;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
        initialized = 1;
    }
    return &instance;
}

void printValue() {
    Singleton* instance = getInstance();
    printf("Value: %d\n", instance->value);
}

void printArray() {
    Singleton* instance = getInstance();
    printf("Array: ");
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    printValue();
    printArray();
    return 0;
}