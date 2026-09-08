#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void fill_array(void* array, int size) {
    int* arr = (int*)array;
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(void* array, int size) {
    int* arr = (int*)array;
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubble_sort(void* array, int size) {
    int* arr = (int*)array;
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    void* myArray = create_array(SIZE);
    fill_array(myArray, SIZE);
    printf("Original Array: ");
    print_array(myArray, SIZE);
    bubble_sort(myArray, SIZE);
    printf("Sorted Array: ");
    print_array(myArray, SIZE);
    free(myArray);
    return 0;
}