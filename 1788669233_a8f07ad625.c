#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} DataContainer;

DataContainer *get_instance() {
    static DataContainer instance = {0};
    if (instance.data == 0) {
        instance.capacity = ARRAY_SIZE;
        instance.data = (int *)malloc(instance.capacity * sizeof(int));
        if (instance.data == 0) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance.size = 0;
        srand(time(NULL));
        for (size_t i = 0; i < instance.capacity; i++) {
            instance.data[i] = rand() % 1000;
        }
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*sort)(DataContainer *container);
} SortStrategy;

void bubble_sort(DataContainer *container) {
    for (size_t i = 0; i < container->size; i++) {
        for (size_t j = 0; j < container->size - i - 1; j++) {
            if (container->data[j] > container->data[j + 1]) {
                int temp = container->data[j];
                container->data[j] = container->data[j + 1];
                container->data[j + 1] = temp;
            }
        }
    }
}

void quick_sort(DataContainer *container, size_t low, size_t high) {
    if (low < high) {
        size_t pivot = container->data[high];
        size_t i = low - 1;
        for (size_t j = low; j < high; j++) {
            if (container->data[j] < pivot) {
                i++;
                int temp = container->data[i];
                container->data[i] = container->data[j];
                container->data[j] = temp;
            }
        }
        int temp = container->data[i + 1];
        container->data[i + 1] = container->data[high];
        container->data[high] = temp;
        size_t pi = i + 1;
        quick_sort(container, low, pi - 1);
        quick_sort(container, pi + 1, high);
    }
}

void sort_strategy_init(SortStrategy *strategy) {
    strategy->sort = bubble_sort;
}

int main() {
    DataContainer *container = get_instance();
    SortStrategy strategy;
    sort_strategy_init(&strategy);
    strategy.sort(container);
    for (size_t i = 0; i < container->size; i++) {
        printf("%d ", container->data[i]);
    }
    printf("\n");
    free(container->data);
    return 0;
}