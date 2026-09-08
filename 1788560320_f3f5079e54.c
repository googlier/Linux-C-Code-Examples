#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Data;

typedef struct {
    void (*operation)(Data*);
} Strategy;

void addOne(Data* data) {
    data->value += 1;
}

void subtractOne(Data* data) {
    data->value -= 1;
}

Strategy* createStrategy(char* type) {
    if (strcmp(type, "add") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->operation = addOne;
        return strategy;
    } else if (strcmp(type, "subtract") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->operation = subtractOne;
        return strategy;
    }
    return NULL;
}

void applyStrategy(Strategy* strategy, Data* data) {
    strategy->operation(data);
}

int main() {
    Data data = {10};
    char type[10];
    srand(time(0));
    int randomType = rand() % 2;
    if (randomType == 0) {
        strcpy(type, "add");
    } else {
        strcpy(type, "subtract");
    }
    Strategy* strategy = createStrategy(type);
    applyStrategy(strategy, &data);
    printf("Result: %d\n", data.value);
    free(strategy);
    return 0;
}