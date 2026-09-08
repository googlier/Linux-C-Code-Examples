#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
    int capacity;
} Vector;

void initVector(Vector *v, int initial_capacity) {
    v->data = (int *)malloc(initial_capacity * sizeof(int));
    v->size = 0;
    v->capacity = initial_capacity;
}

void resizeVector(Vector *v) {
    v->capacity *= 2;
    v->data = (int *)realloc(v->data, v->capacity * sizeof(int));
}

void pushBack(Vector *v, int value) {
    if (v->size == v->capacity)
        resizeVector(v);
    v->data[v->size++] = value;
}

int getElement(Vector *v, int index) {
    if (index < 0 || index >= v->size)
        exit(1);
    return v->data[index];
}

void destroyVector(Vector *v) {
    free(v->data);
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

void bubbleSort(int *arr, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Vector v;
    initVector(&v, 5);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        pushBack(&v, rand() % 100);
    }

    bubbleSort(v.data, v.size);

    printf("Sorted array: ");
    for (int i = 0; i < v.size; i++) {
        printf("%d ", getElement(&v, i));
    }
    printf("\n");

    destroyVector(&v);
    return 0;
}