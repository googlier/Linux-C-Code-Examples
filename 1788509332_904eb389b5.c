#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void fill_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void* filter_array(void* array, int size, int threshold) {
    int* arr = (int*)array;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] > threshold) {
            count++;
        }
    }
    int* filtered = create_array(count);
    int j = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] > threshold) {
            filtered[j++] = arr[i];
        }
    }
    return filtered;
}

void print_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int* array = create_array(SIZE);
    fill_array(array, SIZE);
    printf("Original array: ");
    print_array(array, SIZE);

    int threshold = 50;
    int* filtered = filter_array(array, SIZE, threshold);
    printf("Filtered array (threshold > %d): ", threshold);
    print_array(filtered, SIZE);

    free(array);
    free(filtered);
    return 0;
}