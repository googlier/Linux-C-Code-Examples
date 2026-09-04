#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    int* shuffledArray = shuffleArray(arr, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", shuffledArray[i]);
    }

    return 0;
}