#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int*);

void strategy1(int* data) {
    for (int i = 0; i < SIZE; i++) {
        data[i] = data[i] * 2;
    }
}

void strategy2(int* data) {
    for (int i = 0; i < SIZE; i++) {
        data[i] = data[i] + 5;
    }
}

void strategy3(int* data) {
    for (int i = 0; i < SIZE; i++) {
        data[i] = data[i] - 3;
    }
}

void executeStrategy(Strategy strategy, int* data) {
    strategy(data);
}

int main() {
    srand(time(NULL));

    int data[SIZE];
    for (int i = 0; i < SIZE; i++) {
        data[i] = rand() % 100;
    }

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = {strategy1, strategy2, strategy3};
    int strategyIndex = rand() % 3;

    executeStrategy(strategies[strategyIndex], data);

    printf("Modified Data:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    return 0;
}