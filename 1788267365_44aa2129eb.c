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
    static Singleton instance = {0, NULL};
    if (instance.array == NULL) {
        instance.array = (int*)malloc(SIZE * sizeof(int));
        if (instance.array == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        instance.data = instance.array[0];
    }
    return &instance;
}

void displayData() {
    Singleton *instance = getInstance();
    printf("Data: %d\n", instance->data);
}

int main() {
    displayData();
    return 0;
}