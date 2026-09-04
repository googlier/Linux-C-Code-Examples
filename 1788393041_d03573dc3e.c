#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITERATIONS 1000

typedef struct {
    int value;
    int* array;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.array == NULL) {
        instance.array = (int*)malloc(MAX_ITERATIONS * sizeof(int));
        instance.size = 0;
        srand(time(NULL));
        for (int i = 0; i < MAX_ITERATIONS; i++) {
            instance.array[i] = rand() % 1000;
            instance.size++;
        }
    }
    return &instance;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    printf("Singleton array size: %d\n", singleton->size);
    printf("Random element from array: %d\n", singleton->array[rand() % singleton->size]);
    return 0;
}