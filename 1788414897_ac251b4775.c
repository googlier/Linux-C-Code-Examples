#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generateRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int min_index = i;
        for (int j = i+1; j < n; j++)
            if (arr[j] < arr[min_index])
                min_index = j;
        swap(&arr[min_index], &arr[i]);
    }
}

int main() {
    srand(time(0));
    int n = generateRandomNumber(5, 15);
    int arr[n];
    for (int i = 0; i < n; i++) {
        arr[i] = generateRandomNumber(1, 100);
    }

    selectionSort(arr, n);

    printf("Sorted array: \n");
    for (int i=0; i < n; i++)
        printf("%d ", arr[i]);

    return 0;
}