#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int generate_random_number() {
    return rand() % MAX;
}

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = generate_random_number() + 1;
    int arr[size];

    for (int i = 0; i < size; i++) {
        arr[i] = generate_random_number();
    }

    printf("Original array: ");
    print_array(arr, size);

    bubble_sort(arr, size);

    printf("Sorted array: ");
    print_array(arr, size);

    return 0;
}