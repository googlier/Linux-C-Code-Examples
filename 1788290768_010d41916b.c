#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int count = 0;
    if (count < MAX_INSTANCES && instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        count++;
    }
    return instance;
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

Strategy* getStrategy(char* operation) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (strcmp(operation, "add") == 0) {
        strategy->execute = add;
    } else if (strcmp(operation, "subtract") == 0) {
        strategy->execute = subtract;
    }
    return strategy;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = getStrategy("add");
    printf("Result of adding 5 and 3: %d\n", strategy->execute(5, 3));

    strategy = getStrategy("subtract");
    printf("Result of subtracting 5 from 3: %d\n", strategy->execute(5, 3));

    free(singleton);
    free(strategy);

    return 0;
}