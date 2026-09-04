#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct strategy {
    void (*execute)(int);
} strategy;

void strategy1(int num) {
    printf("Executing strategy 1: %d\n", num * 2);
}

void strategy2(int num) {
    printf("Executing strategy 2: %d\n", num + 10);
}

strategy strategies[] = {strategy1, strategy2};

int main() {
    srand(time(0));
    int choice = rand() % 2; // Randomly choose between strategy1 and strategy2
    int number = rand() % 100; // Random number between 0 and 99

    strategies[choice](number);

    return 0;
}