#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

void* create_random_array(int size) {
    int* array = malloc(size * sizeof(int));
    if (array == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }
    return array;
}

void print_array(void* array, int size) {
    int* int_array = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", int_array[i]);
    }
    printf("\n");
}

void quick_sort(void* array, int left, int right) {
    if (left < right) {
        int pivot = ((int*)array)[right];
        int i = left - 1;
        for (int j = left; j < right; j++) {
            if (((int*)array)[j] <= pivot) {
                i++;
                int temp = ((int*)array)[i];
                ((int*)array)[i] = ((int*)array)[j];
                ((int*)array)[j] = temp;
            }
        }
        int temp = ((int*)array)[i + 1];
        ((int*)array)[i + 1] = ((int*)array)[right];
        ((int*)array)[right] = temp;
        int pi = i + 1;
        quick_sort(array, left, pi - 1);
        quick_sort(array, pi + 1, right);
    }
}

int main() {
    srand(time(NULL));
    void* array = create_random_array(ARRAY_SIZE);
    if (array == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }
    printf("Original array:\n");
    print_array(array, ARRAY_SIZE);
    quick_sort(array, 0, ARRAY_SIZE - 1);
    printf("Sorted array:\n");
    print_array(array, ARRAY_SIZE);
    free(array);
    return 0;
}