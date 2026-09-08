#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* shuffleArray(int* arr, int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
    return arr;
}

void printArray(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int* shuffledArr = shuffleArray(arr, SIZE);
    printArray(shuffledArr, SIZE);
    return 0;
}