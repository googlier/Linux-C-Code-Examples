#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void fillArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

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
    int arr[ARRAY_SIZE];
    fillArray(arr, ARRAY_SIZE);
    int max = findMax(arr, ARRAY_SIZE);
    printf("Max value in the array: %d\n", max);
    return 0;
}