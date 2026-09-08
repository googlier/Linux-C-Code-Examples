#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern
typedef struct {
    int* data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {NULL, 0};
    if (instance.data == NULL) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        instance.size = SIZE;
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy pattern
typedef struct {
    void (*sort)(int*, int);
} SortStrategy;

void bubbleSort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void insertionSort(int* arr, int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

SortStrategy strategies[] = {
    {bubbleSort},
    {insertionSort}
};

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Original data: ");
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");

    int choice = rand() % 2;
    strategies[choice].sort(instance->data, instance->size);

    printf("Sorted data: ");
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");

    return 0;
}