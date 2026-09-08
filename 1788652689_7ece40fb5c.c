#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int* data;
    int size;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

void printArray(Singleton* instance) {
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    Singleton* singleton = getSingleton();
    printArray(singleton);
    return 0;
}