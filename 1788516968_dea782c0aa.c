#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 10 = %d\n", num, num + 10);
}

Strategy strategies[] = {strategyA, strategyB};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

void executeStrategy(int num, int strategyIndex) {
    if (strategyIndex >= 0 && strategyIndex < strategy_count) {
        strategies[strategyIndex](num);
    } else {
        printf("Invalid strategy index\n");
    }
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;
    int strategyIndex = rand() % strategy_count;

    executeStrategy(num, strategyIndex);

    return 0;
}