#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    int i;
    for (i = 0; i < MAX_INSTANCES; i++) {
        if (instance[i] == NULL) {
            instance[i] = (Singleton*)malloc(sizeof(Singleton));
            instance[i]->id = i;
            break;
        }
    }
    if (i == MAX_INSTANCES) {
        printf("Too many instances\n");
        exit(1);
    }
    return instance[i];
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*operation)(int);
} Strategy;

void operationA(int x) {
    printf("Operation A: %d\n", x * x);
}

void operationB(int x) {
    printf("Operation B: %d\n", x + x);
}

void operationC(int x) {
    printf("Operation C: %d\n", x - x);
}

Strategy strategies[] = { {operationA}, {operationB}, {operationC} };

void executeStrategy(Strategy strategy, int x) {
    strategy.operation(x);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton ID: %d\n", singleton->id);

    int randomIndex = rand() % 3;
    Strategy strategy = strategies[randomIndex];
    executeStrategy(strategy, 10);

    return 0;
}