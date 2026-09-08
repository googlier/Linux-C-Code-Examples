#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* (*factory)(void) = NULL;

void* create_strategy_A(void) {
    return malloc(sizeof(int) * ARRAY_SIZE);
}

void* create_strategy_B(void) {
    return calloc(ARRAY_SIZE, sizeof(int));
}

void execute_strategy(void* strategy) {
    int* data = (int*)strategy;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] = rand() % 100;
    }
    printf("Strategy executed\n");
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        factory = create_strategy_A;
    } else {
        factory = create_strategy_B;
    }

    void* strategy = factory();
    execute_strategy(strategy);

    free(strategy);

    return 0;
}