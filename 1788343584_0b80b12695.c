#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void sortAscending(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        for (int j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void sortDescending(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        for (int j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[i] < arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

Strategy strategies[] = {
    {sortAscending},
    {sortDescending}
};

void applyStrategy(Strategy* strategy, int* arr) {
    strategy->execute(arr);
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Singleton* singleton = getInstance(arr[0]);
    printf("Singleton data: %d\n", singleton->data);

    Strategy* strategy = &strategies[rand() % 2];
    applyStrategy(strategy, arr);

    printf("Sorted array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}