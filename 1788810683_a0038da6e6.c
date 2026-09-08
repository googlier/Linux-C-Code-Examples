#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void shuffle(int* arr, int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void array_init(Array* arr, int size) {
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = i + 1;
    }
    shuffle(arr->data, size);
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    array_init(&arr, MAX_NUM);
    print_array(&arr);
    return 0;
}