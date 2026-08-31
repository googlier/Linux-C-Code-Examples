#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void shuffleArray(int arr[], int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = generateRandomNumber(0, i);
        swap(&arr[i], &arr[j]);
    }
}

int main() {
    int arr[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = i + 1;
    }
    shuffleArray(arr, MAX_SIZE);
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}