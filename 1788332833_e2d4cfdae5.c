#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void destroy_array(void* arr) {
    free(arr);
}

void populate_array(void* arr, int size) {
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
    srand(time(0));
    int size = rand() % MAX_SIZE + 1;
    void* arr = create_array(size);
    populate_array(arr, size);
    print_array(arr, size);
    destroy_array(arr);
    return 0;
}