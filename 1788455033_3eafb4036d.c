#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generateRandomNumber(int range) {
    return rand() % range + 1;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    int n = generateRandomNumber(10);
    int arr[n];
    
    for (int i = 0; i < n; i++) {
        arr[i] = generateRandomNumber(100);
    }

    bubbleSort(arr, n);

    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}