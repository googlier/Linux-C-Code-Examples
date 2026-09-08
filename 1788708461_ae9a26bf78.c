#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate a random array of integers and sort it using the Singleton Design Pattern

int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
    }

    qsort(array, ARRAY_SIZE, sizeof(int), compare);

    Singleton* singleton = getInstance();
    singleton->data = array[ARRAY_SIZE / 2];

    printf("Middle element: %d\n", singleton->data);

    free(singleton);

    return 0;
}