#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
    int *array;
} Context;

typedef struct {
    void (*execute)(Context *context);
} Strategy;

void strategyA(Context *context) {
    for (int i = 0; i < SIZE; i++) {
        context->array[i] *= 2;
    }
}

void strategyB(Context *context) {
    for (int i = 0; i < SIZE; i++) {
        context->array[i] += 5;
    }
}

void setStrategy(Context *context, Strategy *strategy) {
    context->execute = strategy->execute;
}

void runStrategy(Context *context) {
    if (context->execute) {
        context->execute(context);
    }
}

int main() {
    srand(time(0));
    Context context = {rand() % 10, (int *)malloc(SIZE * sizeof(int))};
    
    for (int i = 0; i < SIZE; i++) {
        context.array[i] = rand() % 10;
    }

    Strategy strategies[] = { {strategyA}, {strategyB} };
    int choice = rand() % 2;
    setStrategy(&context, &strategies[choice]);
    runStrategy(&context);

    for (int i = 0; i < SIZE; i++) {
        printf("%d ", context.array[i]);
    }
    printf("\n");

    free(context.array);
    return 0;
}