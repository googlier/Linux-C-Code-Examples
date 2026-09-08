#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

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

void fill_array(Array *arr, int min, int max) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = min + rand() % (max - min + 1);
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array *arr = create_array(MAX_SIZE);
    fill_array(arr, 1, 100);
    printf("Original array: ");
    print_array(arr);

    // Using Singleton design pattern to ensure only one instance of the array is used
    static Array *singleton_arr = NULL;
    if (singleton_arr == NULL) {
        singleton_arr = arr;
    }

    printf("Singleton array: ");
    print_array(singleton_arr);

    free(arr->data);
    free(arr);
    return 0;
}