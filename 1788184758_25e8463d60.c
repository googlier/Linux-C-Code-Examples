#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* getStrategy(int operation) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (operation == 1) {
        strategy->execute = add;
    } else {
        strategy->execute = subtract;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int a = rand() % 100;
    int b = rand() % 100;
    int operation = rand() % 2 + 1;

    Strategy* strategy = getStrategy(operation);
    int result = strategy->execute(a, b);
    printf("Operation: %s, Result: %d\n", operation == 1 ? "Add" : "Subtract", result);

    free(singleton);
    free(strategy);

    return 0;
}