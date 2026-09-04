#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Design Pattern
typedef void (*SortingStrategy)(int*, int);

void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void selectionSort(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

int main() {
    int* arr = getInstance();
    int n = ARRAY_SIZE;

    printf("Original Array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    SortingStrategy strategy = bubbleSort;
    strategy(arr, n);

    printf("Sorted Array (Bubble Sort):\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    strategy = selectionSort;
    strategy(arr, n);

    printf("Sorted Array (Selection Sort):\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    freeInstance();

    return 0;
}