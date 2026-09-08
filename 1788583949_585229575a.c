#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void bubble_sort(int arr[], int size);
int* generate_random_array(int size);

int main() {
    srand(time(0));
    int size = rand() % MAX_SIZE + 1;
    int* arr = generate_random_array(size);

    bubble_sort(arr, size);

    printf("Sorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}

int* generate_random_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
    }
    return arr;
}

void bubble_sort(int arr[], int size) {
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