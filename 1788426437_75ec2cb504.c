#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct {
    int* data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {NULL};
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

void printArray() {
    Singleton* instance = getInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    printArray();
    return 0;
}