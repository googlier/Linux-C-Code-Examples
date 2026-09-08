#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[SIZE];
    int count;
    int *next;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0};
    if (instance.count == 0) {
        instance.count = SIZE;
        instance.next = (int*)malloc(SIZE * sizeof(int));
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
            instance.next[i] = i + 1;
        }
        instance.next[SIZE-1] = -1;
    }
    return &instance;
}

int* findElement(int *array, int target) {
    Singleton *instance = getInstance();
    int *index = instance->next;
    while (*index != -1) {
        if (array[*index] == target) {
            return index;
        }
        index = &instance->next[*index];
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    int target = array[rand() % SIZE];
    int *result = findElement(array, target);
    if (result != NULL) {
        printf("Element %d found at index %ld\n", target, result - array);
    } else {
        printf("Element %d not found\n", target);
    }

    return 0;
}