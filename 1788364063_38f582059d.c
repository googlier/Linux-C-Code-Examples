#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int getRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

void shuffleArray(int arr[], int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = getRandomNumber(0, i);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int size = 10;
    int arr[MAX];
    for (int i = 0; i < size; i++) {
        arr[i] = i + 1;
    }

    printf("Original array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    shuffleArray(arr, size);

    printf("Shuffled array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}