#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void fill_array(void* arr, int size) {
    int* array = (int*)arr;
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void print_array(void* arr, int size) {
    int* array = (int*)arr;
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int* array = create_array(SIZE);
    fill_array(array, SIZE);
    printf("Original array: ");
    print_array(array, SIZE);
    free(array);
    return 0;
}