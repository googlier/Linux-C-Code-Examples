#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void fill_array(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        arr[i] = rand() % MAX;
    }
}

void print_array(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubble_sort(int arr[], int n) {
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    int n;
    printf("Enter the number of elements: ");
    scanf("%d", &n);
    int arr[n];
    fill_array(arr, n);
    printf("Original array: ");
    print_array(arr, n);
    bubble_sort(arr, n);
    printf("Sorted array: ");
    print_array(arr, n);
    return 0;
}