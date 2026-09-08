#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* createArray(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

void shuffleArray(int* arr, int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int findMax(int* arr, int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    srand(time(0));
    int* arr = createArray(SIZE);
    shuffleArray(arr, SIZE);
    int max = findMax(arr, SIZE);
    printf("Maximum value: %d\n", max);
    free(arr);
    return 0;
}