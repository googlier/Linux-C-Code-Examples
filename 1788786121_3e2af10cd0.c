#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.array == NULL) {
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*sort)(int*, int);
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
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void setStrategy(Strategy* strategy, void (*sortFunc)(int*, int)) {
    strategy->sort = sortFunc;
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
    int* array;
    int size;
} Context;

void executeStrategy(Context* context) {
    context->strategy->sort(context->array, context->size);
}

int main() {
    Singleton* singleton = getInstance();
    Strategy strategy;
    Context context;
    context.strategy = &strategy;
    context.array = singleton->array;
    context.size = ARRAY_SIZE;

    setStrategy(&strategy, bubbleSort);
    executeStrategy(&context);

    printf("Sorted array using Bubble Sort:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", context.array[i]);
    }
    printf("\n");

    setStrategy(&strategy, insertionSort);
    executeStrategy(&context);

    printf("Sorted array using Insertion Sort:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", context.array[i]);
    }
    printf("\n");

    free(singleton->array);
    return 0;
}