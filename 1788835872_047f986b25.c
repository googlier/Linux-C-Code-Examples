#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Pattern
static int* shared_resource = NULL;
static int initialized = 0;

int* get_shared_resource() {
    if (!initialized) {
        shared_resource = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (shared_resource == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            shared_resource[i] = rand() % 100;
        }
        initialized = 1;
    }
    return shared_resource;
}

// Strategy Pattern
typedef struct {
    void (*sort)(int*, int);
} SortStrategy;

void bubble_sort(int* arr, int n) {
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

void quick_sort(int* arr, int low, int high) {
    if (low < high) {
        int pi = low;
        int temp = arr[high];
        for (int i = low; i < high; i++) {
            if (arr[i] < temp) {
                int temp2 = arr[i];
                arr[i] = arr[pi];
                arr[pi] = temp2;
                pi++;
            }
        }
        int temp2 = arr[high];
        arr[high] = arr[pi];
        arr[pi] = temp2;
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

void sort_array(int* arr, int n, SortStrategy* strategy) {
    strategy->sort(arr, n);
}

int main() {
    srand(time(NULL));

    int* resource = get_shared_resource();
    SortStrategy strategies[] = {{bubble_sort}, {quick_sort}};
    int num_strategies = sizeof(strategies) / sizeof(strategies[0]);

    for (int i = 0; i < num_strategies; i++) {
        printf("Sorting with %s...\n", i == 0 ? "Bubble Sort" : "Quick Sort");
        sort_array(resource, ARRAY_SIZE, &strategies[i]);
        for (int j = 0; j < 5; j++) {
            printf("%d ", resource[j]);
        }
        printf("\n");
    }

    free(shared_resource);
    return 0;
}