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
} Iterator;

void initArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int element) {
    if (arr->size < MAX_NUM) {
        arr->data[arr->size++] = element;
    }
}

Iterator* createIterator(Array *arr) {
    Iterator *iter = (Iterator*)malloc(sizeof(Iterator));
    iter->array = arr;
    return iter;
}

int hasNext(Iterator *iter) {
    return iter->array->size > 0;
}

int next(Iterator *iter) {
    return iter->array->data[--(iter->array->size)];
}

int main() {
    srand(time(NULL));

    Array array;
    initArray(&array);

    for (int i = 0; i < 10; i++) {
        addElement(&array, rand() % 100);
    }

    Iterator *iterator = createIterator(&array);

    printf("Iterator output: ");
    while (hasNext(iterator)) {
        printf("%d ", next(iterator));
    }

    free(iterator);

    return 0;
}