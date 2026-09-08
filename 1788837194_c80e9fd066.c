#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generate_random_number() {
    return rand() % MAX_NUM;
}

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void initialize_array(Array *arr) {
    arr->size = generate_random_number() + 1;
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = generate_random_number();
    }
}

void bubble_sort(Array *arr) {
    int temp;
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array myArray;
    initialize_array(&myArray);
    printf("Original array: ");
    for (int i = 0; i < myArray.size; i++) {
        printf("%d ", myArray.data[i]);
    }
    printf("\n");
    bubble_sort(&myArray);
    printf("Sorted array: ");
    for (int i = 0; i < myArray.size; i++) {
        printf("%d ", myArray.data[i]);
    }
    printf("\n");
    return 0;
}