#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void fill_array_with_random_numbers(int array[], int size, int min, int max) {
    for (int i = 0; i < size; i++) {
        array[i] = generate_random_number(min, max);
    }
}

void print_array(int array[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int binary_search(int array[], int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (array[mid] == target) {
            return mid;
        } else if (array[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

int main() {
    srand(time(NULL));

    int array[SIZE];
    fill_array_with_random_numbers(array, SIZE, 1, 1000);
    printf("Original array: ");
    print_array(array, SIZE);

    qsort(array, SIZE, sizeof(int), (int (*)(const void *, const void *))strcmp);

    printf("Sorted array: ");
    print_array(array, SIZE);

    int target = generate_random_number(1, 1000);
    int result = binary_search(array, SIZE, target);

    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }

    return 0;
}