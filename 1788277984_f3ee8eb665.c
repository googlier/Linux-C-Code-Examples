#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    int *array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.array = (int *)malloc(SIZE * sizeof(int));
        for (int i = 0; i < SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
    printf("Array elements: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", singleton->array[i]);
    }
    printf("\n");
    free(singleton->array);
    return 0;
}