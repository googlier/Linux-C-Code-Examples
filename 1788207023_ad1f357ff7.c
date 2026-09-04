#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void initialize_array(void* array, int size) {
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

void* bubble_sort(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return array;
}

int main() {
    srand(time(NULL));

    void* my_array = create_array(ARRAY_SIZE);
    initialize_array(my_array, ARRAY_SIZE);
    printf("Unsorted Array:\n");
    print_array(my_array, ARRAY_SIZE);

    bubble_sort(my_array, ARRAY_SIZE);
    printf("\nSorted Array:\n");
    print_array(my_array, ARRAY_SIZE);

    free(my_array);
    return 0;
}