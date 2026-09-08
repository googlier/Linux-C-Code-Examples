#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

typedef struct {
    Array *array;
    int (*sort_func)(Array*);
} Sorter;

int bubble_sort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                int temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
    return 0;
}

int insertion_sort(Array *arr) {
    for (int i = 1; i < arr->size; i++) {
        int key = arr->array[i];
        int j = i - 1;
        while (j >= 0 && arr->array[j] > key) {
            arr->array[j + 1] = arr->array[j];
            j = j - 1;
        }
        arr->array[j + 1] = key;
    }
    return 0;
}

int main() {
    srand(time(0));

    Array arr;
    arr.size = ARRAY_SIZE;
    arr.array = (int *)malloc(arr.size * sizeof(int));

    for (int i = 0; i < arr.size; i++) {
        arr.array[i] = rand() % 1000;
    }

    Sorter sorter;
    sorter.array = &arr;

    if (rand() % 2 == 0) {
        sorter.sort_func = bubble_sort;
    } else {
        sorter.sort_func = insertion_sort;
    }

    sorter.sort_func(sorter.array);

    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.array[i]);
    }
    printf("\n");

    free(arr.array);
    return 0;
}