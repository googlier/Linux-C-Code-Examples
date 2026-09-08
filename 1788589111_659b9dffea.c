#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    void (*apply)(int*);
} Strategy;

void strategyA(int* data) {
    *data += 10;
}

void strategyB(int* data) {
    *data *= 2;
}

Strategy strategies[] = { {0, strategyA}, {1, strategyB} };
int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int data = 5;
    int randomIndex = rand() % numStrategies;

    strategies[randomIndex].apply(&data);

    printf("Result: %d\n", data);

    return 0;
}