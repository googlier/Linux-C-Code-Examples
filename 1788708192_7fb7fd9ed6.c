#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 1000

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = rand() % (high - low + 1) + low;
        int temp = arr[pi];
        arr[pi] = arr[low];
        arr[low] = temp;

        int pivot = arr[low];
        int i = low + 1;
        int j = high;

        while (1) {
            while (i <= j && arr[i] <= pivot)
                i++;
            while (i <= j && arr[j] >= pivot)
                j--;
            if (i <= j) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            } else
                break;
        }

        temp = arr[low];
        arr[low] = arr[j];
        arr[j] = temp;

        quick_sort(arr, low, j - 1);
        quick_sort(arr, j + 1, high);
    }
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++)
        arr[i] = rand() % 10000;

    quick_sort(arr, 0, ARRAY_SIZE - 1);

    for (int i = 0; i < ARRAY_SIZE; i++)
        printf("%d ", arr[i]);

    return 0;
}