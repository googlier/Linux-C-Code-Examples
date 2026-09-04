#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct {
    void (*display)(void*);
} DisplayStrategy;

typedef struct {
    DisplayStrategy strategy;
} Context;

void displayValue(void* data) {
    Data* d = (Data*)data;
    printf("Value: %d\n", d->value);
}

Context* createContext(int value) {
    Context* context = (Context*)malloc(sizeof(Context));
    Data* data = (Data*)malloc(sizeof(Data));
    data->value = value;
    context->strategy.display = displayValue;
    return context;
}

void executeStrategy(Context* context) {
    context->strategy.display(context);
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Context* context = createContext(randomValue);
    executeStrategy(context);
    free(context->strategy.display);
    free(context);
    return 0;
}