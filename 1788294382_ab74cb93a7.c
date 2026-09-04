#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
    int count;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        instance.count = 0;
        srand(time(NULL));
        for (int i = 0; i < instance.size; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

int getRandomElement() {
    Singleton *instance = getInstance();
    if (instance->count >= instance->size) {
        printf("Array is full\n");
        return -1;
    }
    return instance->data[instance->count++];
}

int main() {
    for (int i = 0; i < 10; i++) {
        printf("Random Element: %d\n", getRandomElement());
    }
    return 0;
}