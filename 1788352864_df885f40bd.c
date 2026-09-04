#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void populate_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_NUM;
    }
}

void sort_array(void* array, int size) {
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
}

void print_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int size = 10;
    void* array = create_array(size);
    populate_array(array, size);
    sort_array(array, size);
    print_array(array, size);
    free(array);
    return 0;
}