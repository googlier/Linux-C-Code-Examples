#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int number;
} Data;

typedef struct {
    void (*operation)(Data*);
} Strategy;

void addOne(Data* data) {
    data->number += 1;
}

void multiplyByTwo(Data* data) {
    data->number *= 2;
}

void applyStrategy(Strategy strategy, Data* data) {
    strategy.operation(data);
}

int main() {
    srand(time(NULL));
    Data data = {rand() % MAX_NUM};
    Strategy strategies[] = {{addOne}, {multiplyByTwo}};
    int strategyIndex = rand() % 2;

    printf("Initial number: %d\n", data.number);
    applyStrategy(strategies[strategyIndex], &data);
    printf("After applying strategy: %d\n", data.number);

    return 0;
}