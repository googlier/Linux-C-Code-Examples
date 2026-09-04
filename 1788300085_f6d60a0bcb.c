#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int first_time = 1;
    if (first_time) {
        instance.value = rand() % 100;
        first_time = 0;
    }
    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int, int);

void strategyA(int a, int b) {
    printf("Strategy A: %d + %d = %d\n", a, b, a + b);
}

void strategyB(int a, int b) {
    printf("Strategy B: %d * %d = %d\n", a, b, a * b);
}

int main() {
    srand(time(NULL));

    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = {strategyA, strategyB};
    int choice = rand() % 2;

    strategies[choice](array[0], array[1]);

    return 0;
}