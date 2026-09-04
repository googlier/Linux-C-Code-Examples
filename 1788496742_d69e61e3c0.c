#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void strategyA(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = arr[i] * 2;
    }
}

void strategyB(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = arr[i] + 1;
    }
}

// Context using Strategy
typedef struct Context {
    Strategy* strategy;
    int array[ARRAY_SIZE];
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->array);
}

int main() {
    srand(time(NULL));

    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Context context;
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

    Singleton* singleton = getInstance();
    singleton->value = 42;
    printf("Singleton Value: %d\n", singleton->value);

    free(singleton);

    return 0;
}