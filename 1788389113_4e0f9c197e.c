#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int random_number_generator(int min, int max) {
    return rand() % (max - min + 1) + min;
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

int main() {
    srand(time(0));
    int n = random_number_generator(5, 20);
    int arr[n];
    for (int i = 0; i < n; i++)
        arr[i] = random_number_generator(1, 100);
    selection_sort(arr, n);
    printf("Sorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    return 0;
}