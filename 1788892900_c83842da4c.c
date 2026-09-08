#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Design Pattern: Singleton
static int instance = -1;

int getInstance() {
    if (instance == -1) {
        instance = 42; // Random number generation logic
    }
    return instance;
}

// Problem: Implement a function to shuffle an array using Fisher-Yates algorithm
void shuffleArray(int arr[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    shuffleArray(arr, n);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nInstance Value: %d\n", getInstance());
    return 0;
}