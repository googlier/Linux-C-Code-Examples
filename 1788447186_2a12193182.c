#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct strategy {
    void (*execute)(void);
} strategy_t;

void strategy1(void) {
    printf("Executing Strategy 1\n");
}

void strategy2(void) {
    printf("Executing Strategy 2\n");
}

void strategy3(void) {
    printf("Executing Strategy 3\n");
}

strategy_t strategies[] = { {strategy1}, {strategy2}, {strategy3} };

void run_strategy(void) {
    srand(time(NULL));
    int index = rand() % 3;
    strategies[index].execute();
}

int main(void) {
    run_strategy();
    return 0;
}