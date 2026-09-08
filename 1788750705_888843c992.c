#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int arr[SIZE];
    int size;
} Array;

Array* create_array(int *elements, int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    for(int i = 0; i < size; i++) {
        arr->arr[i] = elements[i];
    }
    return arr;
}

void print_array(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->arr[i]);
    }
    printf("\n");
}

void reverse_array(Array *arr) {
    int start = 0;
    int end = arr->size - 1;
    while(start < end) {
        int temp = arr->arr[start];
        arr->arr[start] = arr->arr[end];
        arr->arr[end] = temp;
        start++;
        end--;
    }
}

int main() {
    srand(time(0));
    int elements[SIZE];
    for(int i = 0; i < SIZE; i++) {
        elements[i] = rand() % 100;
    }

    Array *arr = create_array(elements, SIZE);
    printf("Original array: ");
    print_array(arr);

    reverse_array(arr);
    printf("Reversed array: ");
    print_array(arr);

    free(arr);
    return 0;
}