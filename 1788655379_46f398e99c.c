#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int findMax(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 1000;
    }
    int max = findMax(arr, SIZE);
    printf("Max value in the array: %d\n", max);
    return 0;
}