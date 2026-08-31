#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int* data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int*, int);
} Strategy;

void sortAscending(int* arr, int n) {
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

void sortDescending(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] < arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

Strategy strategies[] = {
    {sortAscending},
    {sortDescending}
};

// Factory Pattern
typedef struct Factory {
    Strategy* createStrategy(int type) {
        return &strategies[type % 2];
    }
} Factory;

int main() {
    srand(time(NULL));
    Factory factory;
    Strategy* strategy = factory.createStrategy(rand() % 2);
    Singleton* singleton = getInstance();
    int* data = singleton->data;

    printf("Before Sorting: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    strategy->execute(data, ARRAY_SIZE);

    printf("After Sorting: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    return 0;
}