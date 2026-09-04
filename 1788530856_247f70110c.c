#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.array == NULL) {
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int value) {
    printf("Operation A: %d\n", value);
}

void operationB(int value) {
    printf("Operation B: %d\n", value);
}

Strategy strategies[] = { {operationA}, {operationB} };

void executeStrategy(Strategy strategy, int value) {
    strategy.operation(value);
}

int main() {
    Singleton* singleton = getInstance();
    int randomIndex = rand() % ARRAY_SIZE;
    int value = singleton->array[randomIndex];
    int strategyIndex = rand() % 2;

    executeStrategy(strategies[strategyIndex], value);

    free(singleton->array);
    return 0;
}