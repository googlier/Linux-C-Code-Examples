#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

Array* create_array() {
    Array* array = (Array*)malloc(sizeof(Array));
    if (array == NULL) {
        return NULL;
    }
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array->data[i] = rand() % 100;
    }
    return array;
}

void print_array(Array* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void* quicksort(void* array) {
    Array* arr = (Array*)array;
    int left = 0;
    int right = ARRAY_SIZE - 1;
    while (left < right) {
        int pivot = arr->data[left];
        int i = left;
        int j = right;
        while (i < j) {
            while (arr->data[j] >= pivot && i < j) {
                j--;
            }
            arr->data[i] = arr->data[j];
            while (arr->data[i] <= pivot && i < j) {
                i++;
            }
            arr->data[j] = arr->data[i];
        }
        arr->data[i] = pivot;
        left = i + 1;
        right = i - 1;
    }
    return array;
}

int main() {
    Array* array = create_array();
    if (array == NULL) {
        printf("Failed to create array\n");
        return 1;
    }
    printf("Original array: ");
    print_array(array);
    quicksort(array);
    printf("Sorted array: ");
    print_array(array);
    free(array);
    return 0;
}