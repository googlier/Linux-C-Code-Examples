#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int value;
    struct Singleton *instance;
} *singletonInstance = NULL;

struct Singleton* getSingletonInstance(int val) {
    if (singletonInstance == NULL) {
        singletonInstance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singletonInstance->value = val;
        singletonInstance->instance = singletonInstance;
    }
    return singletonInstance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Strategy *strategy, int (*operation)(int, int)) {
    strategy->execute = operation;
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 2;

    Strategy strategy;
    if (choice == 0) {
        setStrategy(&strategy, add);
    } else {
        setStrategy(&strategy, subtract);
    }

    struct Singleton *instance = getSingletonInstance(a + b);
    printf("Random numbers: %d, %d\n", a, b);
    printf("Operation: %s\n", choice == 0 ? "Add" : "Subtract");
    printf("Result: %d\n", strategy.execute(a, b));
    printf("Singleton Value: %d\n", instance->value);

    return 0;
}