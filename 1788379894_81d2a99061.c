#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

// Strategy Pattern
typedef struct strategy {
    void (*execute)(int[], int);
} Strategy;

void bubbleSort(int arr[], int n) {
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

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

void insertionSort(int arr[], int n) {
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

// Context
typedef struct context {
    Strategy* strategy;
    int* data;
    int size;
} Context;

void context_setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void context_execute(Context* context) {
    context->strategy->execute(context->data, context->size);
}

// Usage
int main() {
    srand(time(NULL));
    int size = rand() % (MAX - 50 + 1) + 50;
    int* data = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        data[i] = rand() % 1000;
    }

    Context context;
    context.data = data;
    context.size = size;

    Strategy strategies[] = {
        { bubbleSort },
        { selectionSort },
        { insertionSort }
    };

    int strategy_index = rand() % 3;
    context_setStrategy(&context, &strategies[strategy_index]);

    context_execute(&context);

    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free(data);
    return 0;
}