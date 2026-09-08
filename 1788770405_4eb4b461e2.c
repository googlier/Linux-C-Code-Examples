#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

void swap(Box *a, Box *b) {
    Box temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Box arr[], int low, int high) {
    int pivot = arr[high].value;
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j].value < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(Box arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    int n = 10;
    Box boxes[n];
    for (int i = 0; i < n; i++) {
        boxes[i].value = rand() % 100;
    }

    quickSort(boxes, 0, n - 1);

    for (int i = 0; i < n; i++) {
        printf("%d ", boxes[i].value);
    }

    return 0;
}