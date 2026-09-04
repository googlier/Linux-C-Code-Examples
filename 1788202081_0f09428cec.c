#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
#define SingletonType struct Singleton

SingletonType* getInstance() {
    static SingletonType instance;
    return &instance;
}

typedef void (*Strategy)(int*);

void strategyA(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = arr[i] * 2;
    }
}

void strategyB(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = arr[i] * 3;
    }
}

typedef struct {
    Strategy execute;
} StrategyContext;

StrategyContext* createStrategyContext(char* strategyType) {
    StrategyContext* context = malloc(sizeof(StrategyContext));
    if (strcmp(strategyType, "A") == 0) {
        context->execute = strategyA;
    } else if (strcmp(strategyType, "B") == 0) {
        context->execute = strategyB;
    } else {
        context->execute = NULL;
    }
    return context;
}

int main() {
    srand(time(0));
    char strategyType = 'A' + rand() % 2;

    int* array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 10;
    }

    StrategyContext* context = createStrategyContext(&strategyType);
    if (context->execute != NULL) {
        context->execute(array);
    } else {
        printf("Invalid strategy type\n");
    }

    printf("Processed array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    free(array);
    free(context);

    return 0;
}