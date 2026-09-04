#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
typedef struct {
    int *array;
    size_t size;
} SingletonArray;

SingletonArray* getInstance() {
    static SingletonArray instance;
    static int initialized = 0;
    if (!initialized) {
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        for (size_t i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 1000;
        }
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*print)(SingletonArray* instance);
} ArrayFactory;

void printArray(SingletonArray* instance) {
    for (size_t i = 0; i < instance->size; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
}

ArrayFactory factory = {
    .print = printArray
};

int main() {
    srand(time(NULL));
    SingletonArray* arrayInstance = getInstance();
    factory.print(arrayInstance);
    return 0;
}