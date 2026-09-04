#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

void initialize(DynamicArray *array, int size) {
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % 100;
    }
}

void display(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void reverse(DynamicArray *array) {
    for (int i = 0; i < array->size / 2; i++) {
        int temp = array->data[i];
        array->data[i] = array->data[array->size - i - 1];
        array->data[array->size - i - 1] = temp;
    }
}

int main() {
    srand(time(0));
    DynamicArray array;
    initialize(&array, ARRAY_SIZE);
    printf("Original Array: ");
    display(&array);
    reverse(&array);
    printf("Reversed Array: ");
    display(&array);
    free(array.data);
    return 0;
}