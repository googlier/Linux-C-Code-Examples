```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
    srand(time(0));
    for(int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void reverse_array(Array *arr) {
    int temp;
    for(int i = 0; i < arr->size / 2; i++) {
        temp = arr->data[i];
        arr->data[i] = arr->data[arr->size - i - 1];
        arr->data[arr->size - i - 1] = temp;
    }
}

int main() {
    Array *arr = create_array(ARRAY_SIZE);
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    reverse_array(arr);
    printf("Reversed array: ");
    print_array(arr);
    free(arr->data);
    free(arr);
    return 0;
}
```