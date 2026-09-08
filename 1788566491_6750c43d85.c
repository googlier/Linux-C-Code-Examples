#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* StrategyA(void* data) {
    int* num = (int*)data;
    *num = *num * 2;
    return data;
}

void* StrategyB(void* data) {
    int* num = (int*)data;
    *num = *num + 10;
    return data;
}

void executeStrategy(void* (*strategy)(void*), void* data) {
    strategy(data);
}

int main() {
    srand(time(NULL));
    int number = rand() % 100;

    void* (*strategy)(void*) = NULL;
    if (rand() % 2 == 0) {
        strategy = StrategyA;
    } else {
        strategy = StrategyB;
    }

    executeStrategy(strategy, &number);

    printf("Result: %d\n", number);

    return 0;
}