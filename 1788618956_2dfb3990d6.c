#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Array;

typedef struct {
    Array *arr;
    int index;
} Iterator;

void initArray(Array *arr) {
    arr->size = 0;
}

void insertArray(Array *arr, int value) {
    if (arr->size < MAX) {
        arr->data[arr->size++] = value;
    }
}

int getArray(Array *arr, int index) {
    if (index >= 0 && index < arr->size) {
        return arr->data[index];
    }
    return -1;
}

void initIterator(Iterator *iter, Array *arr) {
    iter->arr = arr;
    iter->index = 0;
}

int hasNext(Iterator *iter) {
    return iter->index < iter->arr->size;
}

int next(Iterator *iter) {
    if (iter->index < iter->arr->size) {
        return iter->arr->data[iter->index++];
    }
    return -1;
}

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < 10; i++) {
        insertArray(&arr, rand() % 100);
    }

    Iterator iter;
    initIterator(&iter, &arr);

    while (hasNext(&iter)) {
        printf("%d ", next(&iter));
    }

    return 0;
}