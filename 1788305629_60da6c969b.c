#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void populate_array(void* arr, int size) {
    int* array = (int*)arr;
    for(int i = 0; i < size; i++) {
        array[i] = rand() % MAX;
    }
}

void print_array(void* arr, int size) {
    int* array = (int*)arr;
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void sort_array(void* arr, int size) {
    int* array = (int*)arr;
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int size = 10;
    void* array = create_array(size);
    populate_array(array, size);
    printf("Original Array:\n");
    print_array(array, size);
    sort_array(array, size);
    printf("Sorted Array:\n");
    print_array(array, size);
    free(array);
    return 0;
}