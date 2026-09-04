#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

void bubble_sort(int arr[], int n) {
    int i, j;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void print_array(int arr[], int size) {
    int i;
    for (i=0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[MAX];
    int n = sizeof(arr)/sizeof(arr[0]);
    int i;

    for (i = 0; i < n; i++)
        arr[i] = rand() % 100;

    printf("Original array: \n");
    print_array(arr, n);

    bubble_sort(arr, n);

    printf("Sorted array: \n");
    print_array(arr, n);

    return 0;
}