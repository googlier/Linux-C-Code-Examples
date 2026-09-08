#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

typedef struct {
    int *data;
    int size;
} DynamicArray;

void init(DynamicArray *array, int size) {
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % 1000;
    }
}

void display(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void sort(DynamicArray *array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                int temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    DynamicArray array;
    init(&array, ARRAY_SIZE);
    sort(&array);
    display(&array);
    free(array.data);
    return 0;
}