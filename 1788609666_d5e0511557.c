#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void selection_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            int temp = arr[min_idx];
            arr[min_idx] = arr[i];
            arr[i] = temp;
        }
    }
}

int main() {
    srand(time(NULL));
    int arr[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        arr[i] = rand() % 1000;
    }

    selection_sort(arr, MAX_NUM);

    for (int i = 0; i < MAX_NUM; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}