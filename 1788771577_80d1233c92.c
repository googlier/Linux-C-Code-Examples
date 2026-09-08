#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generateRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pivot = generateRandomNumber(low, high);
        int i = low - 1, j;
        int temp;
        for (j = low; j < high; j++) {
            if (arr[j] < arr[pivot]) {
                i++;
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pi = i + 1;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    int arr[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        arr[i] = generateRandomNumber(1, 1000);
    }
    quickSort(arr, 0, MAX_NUM - 1);
    for (int i = 0; i < MAX_NUM; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}