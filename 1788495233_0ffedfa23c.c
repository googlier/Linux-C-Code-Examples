#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int data;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        initialized = 1;
    }

    return &instance;
}

int getElement(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < ARRAY_SIZE) {
        return instance->array[index];
    } else {
        printf("Index out of bounds\n");
        return -1;
    }
}

int main() {
    int index = rand() % ARRAY_SIZE;
    printf("Random element at index %d is %d\n", index, getElement(index));
    return 0;
}