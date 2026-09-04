#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int *)malloc(sizeof(int) * ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    int sum = 0;
    for (int i = 0; i < singleton->size; i++) {
        sum += singleton->data[i];
    }
    printf("Sum of array elements: %d\n", sum);
    return 0;
}