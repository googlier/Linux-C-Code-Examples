#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int compare(const void * a, const void * b) {
    return ( *(int*)a - *(int*)b );
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int partition(int arr[], int low, int high) {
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
    return (i + 1);
}

int main() {
    srand(time(0));
    int arr[MAX];
    for(int i = 0; i < MAX; i++) {
        arr[i] = rand() % MAX;
    }

    quick_sort(arr, 0, MAX - 1);

    printf("Sorted array: \n");
    for(int i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}