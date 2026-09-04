#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* getStrategy(char* strategyType) {
    if (strcmp(strategyType, "add") == 0) {
        Strategy* addStrategy = (Strategy*)malloc(sizeof(Strategy));
        addStrategy->operation = add;
        return addStrategy;
    } else if (strcmp(strategyType, "subtract") == 0) {
        Strategy* subtractStrategy = (Strategy*)malloc(sizeof(Strategy));
        subtractStrategy->operation = subtract;
        return subtractStrategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    char* strategyType = "add";
    Strategy* strategy = getStrategy(strategyType);
    int a = rand() % 50;
    int b = rand() % 50;
    int result = strategy->operation(a, b);
    printf("Result using %s strategy: %d\n", strategyType, result);

    free(singleton);
    free(strategy);

    return 0;
}