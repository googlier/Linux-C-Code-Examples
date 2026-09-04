#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % MAX;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int num) {
    printf("Operation A: %d\n", num * num);
}

void operationB(int num) {
    printf("Operation B: %d\n", num + 10);
}

Strategy strategies[] = { {operationA}, {operationB} };

void executeStrategy(Strategy *strategy, int num) {
    strategy->operation(num);
}

int main() {
    srand(time(NULL));

    int *num = getInstance();
    Strategy strategy = strategies[rand() % 2];

    executeStrategy(&strategy, *num);

    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }

    return 0;
}