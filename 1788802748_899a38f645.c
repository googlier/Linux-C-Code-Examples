#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % MAX_SIZE;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int size;
    int* data;
} Array;

Array* createArray(int size) {
    Array* array = (Array*)malloc(sizeof(Array));
    array->size = size;
    array->data = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % MAX_SIZE;
    }
    return array;
}

void freeArray(Array* array) {
    free(array->data);
    free(array);
}

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

void observe(Observer* observer, int value) {
    observer->update(value);
}

void updateObserver(int value) {
    printf("Value observed: %d\n", value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Array* array = createArray(10);
    printf("Array Elements: ");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");

    Observer observer;
    observer.update = updateObserver;

    observe(&observer, singleton->value);
    observe(&observer, array->data[0]);

    freeArray(array);

    return 0;
}