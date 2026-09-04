#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

typedef struct {
    Array *array;
    int (*add)(Array *, int);
    int (*remove)(Array *, int);
    void (*display)(Array *);
} ArrayHandler;

int addToArray(Array *array, int value) {
    if (array->size >= MAX_NUM) {
        return -1;
    }
    array->data[array->size++] = value;
    return 0;
}

int removeFromArray(Array *array, int value) {
    for (int i = 0; i < array->size; i++) {
        if (array->data[i] == value) {
            for (int j = i; j < array->size - 1; j++) {
                array->data[j] = array->data[j + 1];
            }
            array->size--;
            return 0;
        }
    }
    return -1;
}

void displayArray(Array *array) {
    printf("[");
    for (int i = 0; i < array->size; i++) {
        printf("%d", array->data[i]);
        if (i < array->size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

ArrayHandler createArrayHandler() {
    ArrayHandler handler;
    Array *array = (Array *)malloc(sizeof(Array));
    array->size = 0;
    handler.array = array;
    handler.add = addToArray;
    handler.remove = removeFromArray;
    handler.display = displayArray;
    return handler;
}

int main() {
    srand(time(0));
    ArrayHandler handler = createArrayHandler();

    for (int i = 0; i < 10; i++) {
        int value = rand() % 100;
        handler.add(handler.array, value);
    }

    printf("Initial Array: ");
    handler.display(handler.array);

    int removeValue = handler.array->data[rand() % handler.array->size];
    handler.remove(handler.array, removeValue);

    printf("Array after removing %d: ", removeValue);
    handler.display(handler.array);

    free(handler.array);
    return 0;
}