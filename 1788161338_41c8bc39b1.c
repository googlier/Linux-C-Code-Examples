#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* create_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int find_max(int* arr, int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    int* arr = create_array(SIZE);
    print_array(arr, SIZE);
    int max = find_max(arr, SIZE);
    printf("Max element: %d\n", max);
    free(arr);
    return 0;
}