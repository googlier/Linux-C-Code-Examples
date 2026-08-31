#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

typedef struct {
    Array* array;
    int (*get)(struct Array*, int);
    void (*set)(struct Array*, int, int);
} ArrayAdapter;

int get(Array* arr, int index) {
    if (index < 0 || index >= arr->size) {
        return -1;
    }
    return arr->data[index];
}

void set(Array* arr, int index, int value) {
    if (index >= 0 && index < arr->size) {
        arr->data[index] = value;
    }
}

int main() {
    srand(time(NULL));

    Array arr;
    arr.size = rand() % MAX_SIZE + 1;
    for (int i = 0; i < arr.size; i++) {
        arr.data[i] = rand() % 100;
    }

    ArrayAdapter adapter;
    adapter.array = &arr;
    adapter.get = get;
    adapter.set = set;

    int index = rand() % arr.size;
    int value = adapter.get(&arr, index);
    printf("Original value at index %d: %d\n", index, value);

    int new_value = rand() % 100;
    adapter.set(&arr, index, new_value);
    value = adapter.get(&arr, index);
    printf("Updated value at index %d: %d\n", index, value);

    return 0;
}