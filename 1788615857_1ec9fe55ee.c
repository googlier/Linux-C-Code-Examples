#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (instance == NULL) {
            return NULL;
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void executeStrategyA(int* data) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] *= 2;
    }
}

void executeStrategyB(int* data) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] += 10;
    }
}

void executeStrategyC(int* data) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] /= 3;
    }
}

int main() {
    srand(time(0));

    int* data = getInstance();
    if (data == NULL) {
        fprintf(stderr, "Failed to get instance\n");
        return 1;
    }

    Strategy strategy;
    int choice = rand() % 3;

    if (choice == 0) {
        strategy.execute = executeStrategyA;
    } else if (choice == 1) {
        strategy.execute = executeStrategyB;
    } else {
        strategy.execute = executeStrategyC;
    }

    strategy.execute(data);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    freeInstance();

    return 0;
}