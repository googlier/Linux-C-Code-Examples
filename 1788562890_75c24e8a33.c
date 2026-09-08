#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Array;

void initialize_array(Array *arr) {
    arr->count = 0;
}

void add_element(Array *arr, int element) {
    if (arr->count < ARRAY_SIZE) {
        arr->data[arr->count++] = element;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->count; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    initialize_array(&arr);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(&arr, rand() % 100);
    }

    bubble_sort(arr.data, arr.count);
    print_array(&arr);

    return 0;
}