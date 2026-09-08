#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;
static int value = 0;

int getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand() % 100;  // Random value between 0 and 99
    }
    return *instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int addOne(int num) {
    return num + 1;
}

int multiplyByTwo(int num) {
    return num * 2;
}

void executeStrategy(Strategy *strategy, int num) {
    int result = strategy->execute(num);
    printf("Result: %d\n", result);
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    printf("Singleton Value: %d\n", getInstance());
    printf("Singleton Value: %d\n", getInstance());
    freeInstance();

    // Strategy Usage
    Strategy strategies[] = {
        {addOne},
        {multiplyByTwo}
    };

    int num = getInstance();
    for (int i = 0; i < 2; i++) {
        executeStrategy(&strategies[i], num);
    }

    return 0;
}