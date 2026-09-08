#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int *generate_array(int size) {
    int *array = malloc(size * sizeof(int));
    if (array == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    for (int i = 0; i < size; i++) {
        array[i] = rand() % MAX_NUM;
    }
    return array;
}

void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void quicksort(int *array, int low, int high) {
    if (low < high) {
        int pivot = array[high];
        int i = (low - 1);
        for (int j = low; j <= high - 1; j++) {
            if (array[j] < pivot) {
                i++;
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
        int temp = array[i + 1];
        array[i + 1] = array[high];
        array[high] = temp;
        int pi = i + 1;
        quicksort(array, low, pi - 1);
        quicksort(array, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    int size = 10;
    int *array = generate_array(size);
    printf("Original array: ");
    print_array(array, size);
    quicksort(array, 0, size - 1);
    printf("Sorted array: ");
    print_array(array, size);
    free(array);
    return 0;
}