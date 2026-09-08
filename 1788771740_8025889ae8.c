#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
    int *array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.array == NULL) {
        instance.array = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        instance.data = 0;
    }
    return &instance;
}

int main() {
    Singleton* singleton = getInstance();
    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += singleton->array[i];
    }
    singleton->data = sum;
    printf("Sum of array elements: %d\n", singleton->data);
    free(singleton->array);
    return 0;
}