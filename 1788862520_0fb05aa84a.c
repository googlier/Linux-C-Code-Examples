#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (instance.array == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += singleton->array[i];
    }
    printf("Sum of array elements: %d\n", sum);
    free(singleton->array);
    return 0;
}