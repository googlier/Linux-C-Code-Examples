#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *array;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.array = (int *)malloc(size * sizeof(int));
    arr.size = size;
    return arr;
}

void fill_array(Array arr) {
    srand(time(NULL));
    for (int i = 0; i < arr.size; i++) {
        arr.array[i] = rand() % MAX_NUM;
    }
}

void print_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.array[i]);
    }
    printf("\n");
}

void selection_sort(Array arr) {
    for (int i = 0; i < arr.size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < arr.size; j++) {
            if (arr.array[j] < arr.array[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            int temp = arr.array[i];
            arr.array[i] = arr.array[min_index];
            arr.array[min_index] = temp;
        }
    }
}

int main() {
    int size = 10;
    Array arr = create_array(size);
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    selection_sort(arr);
    printf("Sorted array: ");
    print_array(arr);
    free(arr.array);
    return 0;
}