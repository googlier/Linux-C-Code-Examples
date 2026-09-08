#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

// Singleton Design Pattern
typedef struct {
    int* array;
    size_t size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.array == NULL) {
        instance.array = malloc(sizeof(int) * ARRAY_SIZE);
        if (instance.array == NULL) {
            exit(EXIT_FAILURE);
        }
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (size_t i = 0; i < instance.size; i++) {
            instance.array[i] = rand() % 100;
        }
    }
    return &instance;
}

// Singleton Get Method
int getValueAtIndex(Singleton* instance, size_t index) {
    if (index >= instance->size) {
        return -1;
    }
    return instance->array[index];
}

int main() {
    Singleton* singleton = getInstance();
    size_t index = rand() % ARRAY_SIZE;
    printf("Value at index %zu: %d\n", index, getValueAtIndex(singleton, index));
    return 0;
}