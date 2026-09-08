#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int num) {
    printf("Strategy 1: %d * 2 = %d\n", num, num * 2);
}

void strategy2(int num) {
    printf("Strategy 2: %d + 5 = %d\n", num, num + 5);
}

void strategy3(int num) {
    printf("Strategy 3: %d / 3 = %.2f\n", num, (float)num / 3);
}

Strategy strategies[] = {strategy1, strategy2, strategy3};

int main() {
    srand(time(NULL));
    int num = rand() % 100 + 1;
    int strategy_index = rand() % 3;
    strategies[strategy_index](num);
    return 0;
}