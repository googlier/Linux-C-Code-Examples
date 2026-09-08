#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    size_t size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = { .data = NULL, .size = 0 };
    if (instance.data == NULL) {
        instance.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        if (instance.data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        instance.size = ARRAY_SIZE;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int *, size_t);
} Factory;

void populateArray(int *arr, size_t size) {
    for (size_t i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

Factory factory = { .create = populateArray };

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    factory.create(singleton->data, singleton->size);

    printf("Array elements:\n");
    for (size_t i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    free(singleton->data);
    return 0;
}