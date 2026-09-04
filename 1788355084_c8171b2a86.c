#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Command design pattern
typedef struct {
    void (*execute)(void);
} Command;

void printValue() {
    Singleton* singleton = getInstance();
    printf("Value: %d\n", singleton->value);
}

Command createCommand() {
    Command command = { .execute = printValue };
    return command;
}

// Strategy design pattern
typedef struct {
    void (*sort)(int*, int);
} SortStrategy;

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

SortStrategy getSortStrategy(char* strategy) {
    if (strcmp(strategy, "bubble") == 0) {
        SortStrategy strategy = { .sort = bubbleSort };
        return strategy;
    } else {
        SortStrategy strategy = { .sort = insertionSort };
        return strategy;
    }
}

// Main function
int main() {
    srand(time(NULL));

    Command command = createCommand();
    command.execute();

    int arr[] = { 5, 2, 9, 1, 5, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);

    char* strategy = "bubble";
    SortStrategy sortStrategy = getSortStrategy(strategy);
    sortStrategy.sort(arr, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}