#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct {
    void (*apply)(Data*);
} Strategy;

void strategyA(Data* data) {
    data->value *= 2;
}

void strategyB(Data* data) {
    data->value += 10;
}

void contextExecute(Strategy* strategy, Data* data) {
    strategy->apply(data);
}

int main() {
    srand(time(NULL));
    Data data = {rand() % 100};
    Strategy strategy = {strategyA};
    if (rand() % 2 == 0) {
        strategy.apply = strategyB;
    }
    contextExecute(&strategy, &data);
    printf("Result: %d\n", data.value);
    return 0;
}