#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton design pattern
typedef struct {
    int value;
    int *arr;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % MAX_NUM;
        instance.size = rand() % (MAX_NUM / 10) + 5;
        instance.arr = malloc(instance.size * sizeof(int));
        for (int i = 0; i < instance.size; i++) {
            instance.arr[i] = rand() % MAX_NUM;
        }
        initialized = 1;
    }
    return &instance;
}

void printSingleton() {
    Singleton *instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
    printf("Array: ");
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    printSingleton();
    return 0;
}