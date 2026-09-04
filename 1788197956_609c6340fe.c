#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int generate_random_number() {
    return rand() % MAX;
}

void selection_sort(int arr[], int n) {
    int i, j, min_idx, temp;
    for (i = 0; i < n-1; i++) {
        min_idx = i;
        for (j = i+1; j < n; j++)
          if (arr[j] < arr[min_idx])
            min_idx = j;
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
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
    int arr[MAX], n = generate_random_number();
    for(int i=0; i<n; i++){
        arr[i] = generate_random_number();
    }
    printf("Original array: \n");
    print_array(arr, n);
    selection_sort(arr, n);
    printf("Sorted array: \n");
    print_array(arr, n);
    return 0;
}