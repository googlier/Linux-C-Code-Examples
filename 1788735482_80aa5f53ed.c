#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton *instance;
} singleton;

struct Singleton* getInstance() {
    if (singleton.instance == NULL) {
        singleton.instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singleton.data = rand() % 100;
    }
    return singleton.instance;
}

// Strategy Pattern
typedef void (*Strategy)(int*);

void sortBubble(int* arr) {
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void sortQuick(int* arr) {
    // Implementation of quicksort
    // Placeholder for actual implementation
}

void executeStrategy(Strategy strategy, int* arr) {
    strategy(arr);
}

int main() {
    srand(time(NULL));

    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    struct Singleton* instance = getInstance();
    printf("Singleton data: %d\n", instance->data);

    executeStrategy(sortBubble, arr);

    printf("Sorted array (Bubble Sort): ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}