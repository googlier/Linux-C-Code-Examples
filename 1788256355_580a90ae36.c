#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void bubble_sort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    int arr[MAX_SIZE];
    int size = 10;

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    bubble_sort(arr, size);

    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}