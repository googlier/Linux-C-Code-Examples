#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
#define Singleton(type) \
    static type* instance = NULL; \
    type* getInstance() { \
        if (instance == NULL) { \
            instance = (type*)malloc(sizeof(type)); \
            if (instance != NULL) { \
                new (instance) type(); \
            } \
        } \
        return instance; \
    }

typedef struct {
    int data[ARRAY_SIZE];
    int count;
    Singleton(Singleton)
} SingletonArray;

void initialize(SingletonArray* array) {
    array->count = 0;
    srand(time(NULL));
}

void addElement(SingletonArray* array, int value) {
    if (array->count < ARRAY_SIZE) {
        array->data[array->count++] = value;
    }
}

void printArray(SingletonArray* array) {
    for (int i = 0; i < array->count; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    SingletonArray* array = getInstance();
    initialize(array);

    for (int i = 0; i < 15; i++) {
        addElement(array, rand() % 100);
    }

    printArray(array);

    return 0;
}