#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategyA(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = arr[i] * 2;
    }
}

void strategyB(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = arr[i] + 5;
    }
}

void strategyC(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = arr[i] - 3;
    }
}

void executeStrategy(Strategy* strategy, int* arr) {
    strategy->execute(arr);
}

int main() {
    int arr[SIZE];
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 20;
    }

    printf("Original array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    Strategy strategies[] = {{strategyA}, {strategyB}, {strategyC}};
    int strategyIndex = rand() % 3;

    executeStrategy(&strategies[strategyIndex], arr);

    printf("Modified array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}