#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data data;
    void (*operation)(Data*);
} Strategy;

void addOne(Data* data) {
    data->value += 1;
}

void subtractOne(Data* data) {
    data->value -= 1;
}

void executeStrategy(Strategy* strategy, Data* data) {
    strategy->operation(data);
}

int main() {
    Strategy strategies[2] = {{.data = {.value = 0}, .operation = addOne},
                             {.data = {.value = 0}, .operation = subtractOne}};
    int choice = rand() % 2;

    executeStrategy(&strategies[choice], &strategies[choice].data);

    printf("Result: %d\n", strategies[choice].data.value);

    return 0;
}