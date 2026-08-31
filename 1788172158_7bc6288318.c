#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void quick_sort(int *arr, int low, int high) {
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

int main() {
    srand(time(NULL));
    int arr[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        arr[i] = rand() % MAX_NUM;
    }
    quick_sort(arr, 0, MAX_NUM - 1);
    for (int i = 0; i < MAX_NUM; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}