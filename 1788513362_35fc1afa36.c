#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        instance.data = 0;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategyA(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (array[i] % 2 == 0) {
            array[i] *= 2;
        } else {
            array[i] *= 3;
        }
    }
}

void strategyB(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] += 10;
    }
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
    int* array;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy) {
        context->strategy->execute(context->array);
    }
}

int main() {
    Singleton* singleton = getInstance();
    Context context;
    context.array = singleton->array;

    Strategy strategyA = {strategyA};
    Strategy strategyB = {strategyB};

    setStrategy(&context, &strategyA);
    executeStrategy(&context);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", context.array[i]);
    }
    printf("\n");

    setStrategy(&context, &strategyB);
    executeStrategy(&context);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", context.array[i]);
    }
    printf("\n");

    free(singleton->array);

    return 0;
}