#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int value;
    void (*operation)(int*);
} Strategy;

void addOne(int *n) {
    (*n)++;
}

void subtractOne(int *n) {
    (*n)--;
}

void multiplyByTwo(int *n) {
    (*n) *= 2;
}

Strategy strategies[] = {
    {1, addOne},
    {2, subtractOne},
    {3, multiplyByTwo}
};

void executeStrategy(int *number, int strategyId) {
    for (int i = 0; i < sizeof(strategies) / sizeof(strategies[0]); i++) {
        if (strategies[i].value == strategyId) {
            strategies[i].operation(number);
            return;
        }
    }
    printf("Invalid strategy ID\n");
}

int main() {
    srand(time(0));
    int number = rand() % 100;
    int strategyId = rand() % 3 + 1;

    printf("Original number: %d\n", number);
    executeStrategy(&number, strategyId);
    printf("Modified number: %d\n", number);

    return 0;
}