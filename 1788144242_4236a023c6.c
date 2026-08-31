```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int length;
} Array;

void initialize_array(Array *arr) {
    arr->data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    arr->length = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int find_max(Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->length; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

void free_array(Array *arr) {
    free(arr->data);
}

int main() {
    Array arr;
    initialize_array(&arr);
    printf("Original Array: ");
    print_array(&arr);
    int max = find_max(&arr);
    printf("Maximum Element: %d\n", max);
    free_array(&arr);
    return 0;
}
```