#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int init = 0;
    if (!init) {
        instance.array = (int*)malloc(SIZE * sizeof(int));
        if (instance.array == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        instance.data = instance.array[0];
        init = 1;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Random data from array: %d\n", instance->data);
    free(instance->array);
    return 0;
}