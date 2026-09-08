#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void fill_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX;
    }
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int size = 10;
    int* arr = create_array(size);
    fill_array(arr, size);
    print_array(arr, size);
    free(arr);
    return 0;
}