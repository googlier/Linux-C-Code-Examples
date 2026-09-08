#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int* bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
    return arr;
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 5;
    int arr[MAX_NUM];
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100 + 1;
    }

    int* sorted_arr = bubble_sort(arr, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", sorted_arr[i]);
    }
    printf("\n");

    return 0;
}