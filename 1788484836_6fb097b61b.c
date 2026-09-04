#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int* generate_random_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_NUM;
    }
    return arr;
}

void bubble_sort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int size = 10;
    int* arr = generate_random_array(size);
    printf("Original array: ");
    print_array(arr, size);
    bubble_sort(arr, size);
    printf("Sorted array: ");
    print_array(arr, size);
    free(arr);
    return 0;
}