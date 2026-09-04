#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int count;
} DynamicArray;

void initDynamicArray(DynamicArray *array) {
    array->count = 0;
}

void addElement(DynamicArray *array, int element) {
    if (array->count < MAX_NUM) {
        array->data[array->count++] = element;
    }
}

int getElement(DynamicArray *array, int index) {
    if (index >= 0 && index < array->count) {
        return array->data[index];
    }
    return -1;
}

int main() {
    srand(time(0));
    DynamicArray array;
    initDynamicArray(&array);

    for (int i = 0; i < 10; i++) {
        addElement(&array, rand() % 100);
    }

    printf("Random elements: ");
    for (int i = 0; i < array.count; i++) {
        printf("%d ", getElement(&array, i));
    }
    printf("\n");

    return 0;
}