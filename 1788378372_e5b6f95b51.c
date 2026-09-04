#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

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

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE], i;
    for (i = 0; i < ARRAY_SIZE; i++)
        arr[i] = rand() % 100;
    selection_sort(arr, ARRAY_SIZE);
    printf("Sorted array: \n");
    for (i = 0; i < ARRAY_SIZE; i++)
        printf("%d ", arr[i]);
    printf("\n");
    return 0;
}