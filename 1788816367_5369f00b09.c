#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void generate_random_array(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubble_sort(int arr[], int size) {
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
    srand(time(0));
    int arr[ARRAY_SIZE];
    generate_random_array(arr, ARRAY_SIZE);
    printf("Original Array:\n");
    print_array(arr, ARRAY_SIZE);
    bubble_sort(arr, ARRAY_SIZE);
    printf("Sorted Array:\n");
    print_array(arr, ARRAY_SIZE);
    return 0;
}