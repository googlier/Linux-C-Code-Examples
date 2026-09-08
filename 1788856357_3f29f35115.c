#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void shuffle(int arr[], int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        arr[i] = i + 1;
    }
    shuffle(arr, MAX_NUM);
    printArray(arr, MAX_NUM);
    return 0;
}