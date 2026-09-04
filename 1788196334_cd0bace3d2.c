#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int length;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->length = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void free_array(Array *arr) {
    free(arr->data);
    free(arr);
}

void shuffle_array(Array *arr) {
    for (int i = arr->length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int main() {
    srand(time(NULL));
    Array *arr = create_array(SIZE);
    shuffle_array(arr);
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
    free_array(arr);
    return 0;
}