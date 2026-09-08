#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *arr;
    int length;
} Array;

Array* create_array(int size) {
    Array *array = (Array*) malloc(sizeof(Array));
    array->arr = (int*) malloc(size * sizeof(int));
    array->length = size;
    for (int i = 0; i < size; i++) {
        array->arr[i] = rand() % 100;
    }
    return array;
}

void display_array(Array *array) {
    for (int i = 0; i < array->length; i++) {
        printf("%d ", array->arr[i]);
    }
    printf("\n");
}

int find_max(Array *array) {
    int max = array->arr[0];
    for (int i = 1; i < array->length; i++) {
        if (array->arr[i] > max) {
            max = array->arr[i];
        }
    }
    return max;
}

int main() {
    srand(time(0));
    Array *array = create_array(SIZE);
    printf("Original Array: ");
    display_array(array);
    int max = find_max(array);
    printf("Max value in array: %d\n", max);
    free(array->arr);
    free(array);
    return 0;
}