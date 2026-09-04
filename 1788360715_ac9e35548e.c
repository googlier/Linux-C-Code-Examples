#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

void initialize_array(Array *arr) {
    srand(time(0));
    arr->length = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void bubble_sort(Array *arr) {
    for (int i = 0; i < arr->length - 1; i++) {
        for (int j = 0; j < arr->length - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array myArray;
    initialize_array(&myArray);
    bubble_sort(&myArray);
    for (int i = 0; i < myArray.length; i++) {
        printf("%d ", myArray.data[i]);
    }
    return 0;
}