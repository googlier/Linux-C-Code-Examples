#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *getInstance(int size) {
    static Singleton instance = {NULL, 0};
    if (instance.data == NULL) {
        instance.data = (int *)malloc(size * sizeof(int));
        instance.size = size;
        srand(time(NULL));
        for (int i = 0; i < size; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

void printData(Singleton *instance) {
    printf("Data: ");
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    Singleton *instance = getInstance(SIZE);
    printData(instance);
    return 0;
}