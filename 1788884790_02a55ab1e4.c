#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void fillArray(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % MAX;
    }
}

int findMax(int arr[], int size) {
    int max = arr[0];
    for(int i = 1; i < size; i++) {
        if(arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    srand(time(0));
    int size = 10;
    int arr[MAX];

    fillArray(arr, size);
    int max = findMax(arr, size);

    printf("Array: ");
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nMax: %d\n", max);

    return 0;
}