#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*get_value)();
} Singleton;

Singleton* SingletonInstance = NULL;

Singleton* getSingletonInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = (Singleton*)malloc(sizeof(Singleton));
        SingletonInstance->value = rand() % 100;
        SingletonInstance->get_value = (int(*)())(&SingletonInstance->value);
    }
    return SingletonInstance;
}

// Strategy Pattern
typedef struct {
    int (*calculate)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* addStrategy = (Strategy*)malloc(sizeof(Strategy));
addStrategy->calculate = add;

Strategy* subtractStrategy = (Strategy*)malloc(sizeof(Strategy));
subtractStrategy->calculate = subtract;

int main() {
    srand(time(NULL));
    Singleton* instance = getSingletonInstance();
    printf("Random Value: %d\n", instance->get_value());

    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 2;

    Strategy* strategy;
    if (choice == 0) {
        strategy = addStrategy;
    } else {
        strategy = subtractStrategy;
    }

    int result = strategy->calculate(a, b);
    printf("Result of operation: %d\n", result);

    free(instance);
    free(addStrategy);
    free(subtractStrategy);

    return 0;
}