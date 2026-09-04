#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void populate_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void* filter_array(void* array, int size, int (*predicate)(int)) {
    int* arr = (int*)array;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (predicate(arr[i])) {
            count++;
        }
    }
    int* filtered = create_array(count);
    int index = 0;
    for (int i = 0; i < size; i++) {
        if (predicate(arr[i])) {
            filtered[index++] = arr[i];
        }
    }
    return filtered;
}

int is_even(int num) {
    return num % 2 == 0;
}

int main() {
    srand(time(NULL));
    void* array = create_array(SIZE);
    populate_array(array, SIZE);
    printf("Original Array: ");
    print_array(array, SIZE);
    void* filtered = filter_array(array, SIZE, is_even);
    printf("Filtered Array (Even Numbers): ");
    print_array(filtered, SIZE);
    free(array);
    free(filtered);
    return 0;
}