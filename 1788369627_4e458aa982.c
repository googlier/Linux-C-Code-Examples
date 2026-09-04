#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design pattern: Strategy
typedef struct {
    void (*sort)(int arr[], int n);
} SortStrategy;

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

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = low + rand() % (high - low + 1);
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;

        pi = low;
        for (int j = low; j <= high - 1; j++) {
            if (arr[j] < arr[high]) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
                i++;
            }
        }
        temp = arr[i];
        arr[i] = arr[high];
        arr[high] = temp;

        quickSort(arr, low, i - 1);
        quickSort(arr, i + 1, high);
    }
}

void sortArray(int arr[], int n, SortStrategy *strategy) {
    strategy->sort(arr, n);
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    SortStrategy strategies[] = {{bubbleSort}, {quickSort}};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    int choice = rand() % numStrategies;
    sortArray(arr, ARRAY_SIZE, &strategies[choice]);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}