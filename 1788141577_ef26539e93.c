```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int size;
} Array;

void insert(Array *arr, int value) {
    if (arr->size < SIZE) {
        arr->data[arr->size++] = value;
    }
}

int search(Array *arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(0));
    Array arr = {0};
    for (int i = 0; i < 20; i++) {
        insert(&arr, rand() % 100);
    }

    int value = arr.data[rand() % arr.size];
    int index = search(&arr, value);

    printf("Value %d found at index %d\n", value, index);

    return 0;
}
```