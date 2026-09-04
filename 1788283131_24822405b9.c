#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    size_t size;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        if (instance.data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (size_t i = 0; i < instance.size; ++i) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

void displayData() {
    Singleton *instance = getInstance();
    for (size_t i = 0; i < instance->size; ++i) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    displayData();
    return 0;
}