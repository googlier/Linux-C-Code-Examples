#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *array;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.array == NULL) {
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
    }
    return &instance;
}

void displayArray() {
    Singleton *singleton = getInstance();
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->array[i]);
    }
    printf("\n");
}

int main() {
    displayArray();
    return 0;
}