#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef void (*Strategy)(int*);

void strategy1(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] *= 2;
    }
}

void strategy2(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] += 5;
    }
}

void setStrategy(Strategy strategy, int* arr) {
    strategy(arr);
}

int main() {
    srand(time(0));

    int arr[ARRAY_SIZE];

    // Initialize array with random values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 10;
    }

    // Using Singleton Pattern
    Singleton* singleton = getInstance();
    singleton->data = arr[0];

    // Using Strategy Pattern
    Strategy strategy = (rand() % 2 == 0) ? strategy1 : strategy2;
    setStrategy(strategy, arr);

    // Print result
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}