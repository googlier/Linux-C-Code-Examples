#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Strategy pattern
typedef struct {
    void (*execute)(int, int*);
} Strategy;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int n, int arr[]) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void selection_sort(int n, int arr[]) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        swap(&arr[min_idx], &arr[i]);
    }
}

void (*strategy_function(int choice))(int, int*) = NULL;

void set_strategy(int choice) {
    switch (choice) {
        case 1:
            strategy_function = bubble_sort;
            break;
        case 2:
            strategy_function = selection_sort;
            break;
        default:
            printf("Invalid choice\n");
            exit(0);
    }
}

void execute_strategy(int n, int arr[]) {
    if (strategy_function != NULL) {
        strategy_function(n, arr);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    int choice = rand() % 2 + 1;
    set_strategy(choice);

    printf("Array before sorting: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    execute_strategy(ARRAY_SIZE, arr);

    printf("Array after sorting: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}