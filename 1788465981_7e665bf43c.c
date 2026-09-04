#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void shuffle(int arr[], int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[MAX], n = 10;
    for (int i = 0; i < n; i++)
        arr[i] = i + 1;
    shuffle(arr, n);
    printArray(arr, n);
    return 0;
}