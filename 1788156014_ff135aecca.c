#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITERATIONS 10

typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int*)malloc(sizeof(int) * MAX_ITERATIONS);
        if (instance.data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance.size = MAX_ITERATIONS;
        for (int i = 0; i < MAX_ITERATIONS; i++) {
            instance.data[i] = rand() % 100;
        }
        initialized = 1;
    }
    return &instance;
}

void printData() {
    Singleton *instance = getInstance();
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    printData();
    return 0;
}