#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance(int size) {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int *)malloc(size * sizeof(int));
        if (instance.data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        instance.size = size;
        srand(time(NULL));
        for (int i = 0; i < size; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

void printData() {
    Singleton *instance = getInstance(SIZE);
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    printData();
    return 0;
}