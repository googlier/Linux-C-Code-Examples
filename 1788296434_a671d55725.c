#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.data = (int *)malloc(size * sizeof(int));
    arr.size = size;
    for (int i = 0; i < size; i++) {
        arr.data[i] = rand() % 100;
    }
    return arr;
}

void print_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

void shuffle_array(Array *arr) {
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int main() {
    srand(time(0));
    Array arr = create_array(10);
    printf("Original array:\n");
    print_array(arr);
    shuffle_array(&arr);
    printf("Shuffled array:\n");
    print_array(arr);
    free(arr.data);
    return 0;
}