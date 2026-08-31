#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int*, int);
} Strategy;

void bubbleSort(int* arr, int n) {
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

void insertionSort(int* arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i-1;
        while (j >= 0 && arr[j] > key) {
            arr[j+1] = arr[j];
            j = j-1;
        }
        arr[j+1] = key;
    }
}

void sortArray(int* arr, int n, Strategy* strategy) {
    strategy->execute(arr, n);
}

int main() {
    srand(time(0));
    int n = rand() % MAX + 1;
    int arr[MAX];

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % MAX;
    }

    Strategy bubble = { bubbleSort };
    Strategy insertion = { insertionSort };

    printf("Original array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Bubble sorted array:\n");
    sortArray(arr, n, &bubble);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Insertion sorted array:\n");
    sortArray(arr, n, &insertion);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}