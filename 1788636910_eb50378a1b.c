#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void quick_sort(int arr[], int low, int high);
void print_array(int arr[], int size);

int main() {
    srand(time(0));
    int arr[MAX];
    int n = MAX;

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;
    }

    printf("Original array: \n");
    print_array(arr, n);

    quick_sort(arr, 0, n - 1);

    printf("Sorted array: \n");
    print_array(arr, n);

    return 0;
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = (low - 1);

        for (int j = low; j <= high - 1; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;

        int pi = i + 1;

        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}