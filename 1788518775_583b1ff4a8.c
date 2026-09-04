#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *numbers;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array *)malloc(sizeof(Array));
    arr->numbers = (int *)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array_with_random_numbers(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->numbers[i] = rand() % MAX_NUM;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->numbers[i]);
    }
    printf("\n");
}

void sort_array(Array *arr) {
    int temp;
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->numbers[j] > arr->numbers[j + 1]) {
                temp = arr->numbers[j];
                arr->numbers[j] = arr->numbers[j + 1];
                arr->numbers[j + 1] = temp;
            }
        }
    }
}

int main() {
    int size = 10;
    Array *arr = create_array(size);
    fill_array_with_random_numbers(arr);
    printf("Original Array: ");
    print_array(arr);
    sort_array(arr);
    printf("Sorted Array: ");
    print_array(arr);
    free(arr->numbers);
    free(arr);
    return 0;
}